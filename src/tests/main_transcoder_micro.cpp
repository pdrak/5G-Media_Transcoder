/**
	main_transcoder_micro.cpp

	A working 5G-Media UC1 transcoder.

	@author Petros Drakoulis
 
	Notes:	The GPU version requires host to have CUDA 8.0 and its patch + driver >= 396.
			For the concurrent gpu video profiles to work on consumer-grade GPUs, a patch is needed (GitHub repo: keylase/nvidia-patch).
 
	****** How to compile the CPU-only version ******
	1) From project properties, remove the "USE_GPU" preprocessor definition.
	2) Remove these libraries from linker:
	/usr/local/cuda/lib64/libcudart.so
	/usr/local/cuda/lib64/libnppc.so
	/usr/local/cuda/lib64/libnppicc.so
	/usr/local/cuda/lib64/libnppicom.so
	/usr/local/cuda/lib64/libnppig.so
	/usr/local/cuda/lib64/libnppisu.so
	../NvPipe/libNvPipe.so
	3) Remove these headers and sources from project:
	GPUImageTranscoder.h / .cpp
	GPUVideoTranscoder.h / .cpp
	NppJpegCoder.cpp
*/

/////// SWITCHES AND DEFINITIONS

#define VDU_UUID_FIELDNAME "_VNF_IDX"
#define CONF_PATH "../conf/"
#define INPUT_BROKER_IP_FILENAME "input_broker_ip"
#define INPUT_BROKER_PORT_FILENAME "input_broker_port"
#define INPUT_BROKER_TOPIC_FILENAME "input_broker_topic"
#define PRODUCE_PROFILES_FILENAME "produce_profiles"
#define SEND_BROKER_IP_FILENAME "send_broker_ip"
#define SEND_BROKER_PORT_FILENAME "send_broker_port"
#define METRICS_BROKER_IP_FILENAME "metrics_broker_ip"
#define METRICS_BROKER_PORT_FILENAME "metrics_broker_port"
#define NUMBER_OF_PROFILES 6
#define PRINT_METRICS_CONSOLE
#define METRICS_UPDATE_MS 5000
#define CAP_NETWORK_POLLING_RATE_HZ 1500 // Maximum usable value is 1.000.000 Hz due to microseconds timer's resolution.
//#define ALLOW_CONCURRENT_GPU_VIDEO_PROFILES
//#define ENABLE_PASSTHROUGH

/////// INCLUSIONS

#include "CPUImageTranscoder.h"
#ifdef USE_GPU
#include "GPUImageTranscoder.h"
#include "GPUVideoTranscoder.h"
#endif
#include "CortoTranscoder.h"
#include "DracoTranscoder.h"
#include "OpenctmTranscoder.h"
#include "CortoTranscoderExtra.h"
#include "DracoTranscoderExtra.h"
#include "OpenctmTranscoderExtra.h"
#include "TranStruct.h"
#include "mesh_codec_type.h"
#include "EnumToStr.h"
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
#include "networking_kafka_producer.h"
#include "networking_kafka_consumer.h"
#include "Watchdog.h"

/////// GLOBAL VARS TO BE ACCESSIBLE FROM ALL FUNCTIONS

#ifdef USE_GPU
const char VERSION[] = "v2.9.4-GPU";
#else
const char VERSION[] = "v2.9.4-CPU";
#endif
const char ARGS_EXAMPLE[] = "{\"_VNF_IDX\":\"vdu_uuid\",\"input_broker_ip\":\"195.251.117.122\",\"input_broker_port\":\"9092\",\"input_broker_topic\":\"source_topic\",\"produce_profiles\":[1],\"send_broker_ip\":\"195.251.117.122\",\"send_broker_port\":\"9092\",\"metrics_broker_ip\":\"195.251.117.122\",\"metrics_broker_port\":\"9092\"}";
static std::shared_ptr<MeshTranscoder> in_mesh_decoder; // Automatically initialized in TranStruct.
static std::shared_ptr<MeshTranscoder> out_mesh_encoder[NUMBER_OF_PROFILES];
static std::shared_ptr<ImageTranscoder> in_textures_decoder[NUMBER_OF_PROFILES];
static std::shared_ptr<ImageTranscoder> out_textures_encoder[NUMBER_OF_PROFILES];
static std::vector<int> profiles;

/////// FUNCTIONS

void clean_profiles() // Make sure that profiles list complies with basic assumptions.
{
	// Delete passthrough and out-of-range.
	profiles.erase(std::remove_if(profiles.begin(), profiles.end(), [](const int& i){ // Erase option if satisfies theese criteria.
		return  // Erase out-of-bounds codes.
		   i <= 0
		|| i >= NUMBER_OF_PROFILES 
#ifndef USE_GPU // Erase all GPU profile codes.
		|| i == 3
		|| i == 4
		|| i == 5
#endif
		;}
	), profiles.end());
	
	// Delete duplicates.
	auto end = profiles.end();
	for (auto it = profiles.begin(); it != end; ++it)
		end = std::remove(it + 1, end, *it); // Simply puts erased elements at the end of the vector.
	profiles.erase(end, profiles.end()); // Removes erased elements from the end of the vector.
	
#ifndef ALLOW_CONCURRENT_GPU_VIDEO_PROFILES
	// Delete surplus gpu-video profiles.
	for (int i = 0; i < profiles.size(); i++)
		if (profiles[i] == 3 || profiles[i] == 4 || profiles[i] == 5) 
			while (++i < profiles.size())
				if (profiles[i] == 3 || profiles[i] == 4 || profiles[i] == 5) // Keep the first one because it has a higher priority.
				{
					profiles.erase(profiles.begin() + i);
					i--;
				}
#endif
}

inline void set_passthrough() // Ftiaxnontai PANTA eikonika oi codecs tou passthrough oste na mporoune na klithoun oi getType(), getProcessingUnit() kai na mporoun na xrisimopoiithoun ta kommatia pou exei koina me tis paragomenes poiotites.
{ // AN ALLAKSOUN TA SPECS TOY SOURCE (PASSTHROUGH) PREPEI TA PARAKATO NA ALLAKSOYN OSTE NA ANTANAKLOUN TIS ALLAGES !!!
	in_mesh_decoder = std::make_shared<DracoTranscoderExtra>();
	out_mesh_encoder[0] = std::make_shared<DracoTranscoderExtra>();
	out_mesh_encoder[0]->setQuality(MeshTranscoder::quality::MID_HIGH); // 10 bits
	in_textures_decoder[0] = std::make_shared<CPUImageTranscoder>();
	out_textures_encoder[0] = in_textures_decoder[0]; // No need to make a seperate object
	out_textures_encoder[0]->setQuality(ImageTranscoder::quality::VERY_HIGH); // downscale 1.0 jpeg 30
}

void set_codecs_for_profiles()
{
	// Make sure that profiles list complies with basic assumptions.
	clean_profiles();
	
	// Destroy unused codecs and create the ones needed.
	for (int i = 1; i < NUMBER_OF_PROFILES; i++) // Starts from 1 because 0 is passthrough and should never be changed.
	{
		// An einai energo afto to profil alla den yparxei stin profiles, katestrepse tous codecs tou.
		if (out_textures_encoder[i] && std::find(profiles.begin(), profiles.end(), i) == profiles.end())
		{
			out_mesh_encoder[i].reset();
			in_textures_decoder[i].reset();
			out_textures_encoder[i].reset();
		}
		// An den einai energo afto to profil alla yparxei stin profiles, dimiourgise tous codec tou.
		else if (!out_textures_encoder[i] && std::find(profiles.begin(), profiles.end(), i) != profiles.end())
		{
			switch (i)
			{
			case 1:
			{
				out_mesh_encoder[1] = std::make_shared<DracoTranscoderExtra>();
				out_mesh_encoder[1]->setQuality(MeshTranscoder::quality::MID); // 9 bits
				in_textures_decoder[1] = std::make_shared<CPUImageTranscoder>();
				out_textures_encoder[1] = in_textures_decoder[1]; // No need to make a seperate object
				out_textures_encoder[1]->setQuality(ImageTranscoder::quality::HIGH); // downscale 0.9 jpeg 30
				break;
			}
			case 2:
			{
				out_mesh_encoder[2] = std::make_shared<DracoTranscoderExtra>();
				out_mesh_encoder[2]->setQuality(MeshTranscoder::quality::LOW); // 8 bits
				in_textures_decoder[2] = std::make_shared<CPUImageTranscoder>();
				out_textures_encoder[2] = in_textures_decoder[2]; // No need to make a seperate object
				out_textures_encoder[2]->setQuality(ImageTranscoder::quality::MID_HIGH); // downscale 0.8 jpeg 30
				break;
			}
#ifdef USE_GPU
			case 3:
			{
				out_mesh_encoder[3] = std::make_shared<DracoTranscoderExtra>();
				out_mesh_encoder[3]->setQuality(MeshTranscoder::quality::LOW); // 8 bits
				in_textures_decoder[3] = std::make_shared<GPUImageTranscoder>();
				out_textures_encoder[3] = std::make_shared<GPUVideoTranscoder>(true, false);
				out_textures_encoder[3]->setQuality(ImageTranscoder::quality::VERY_LOW); // hevc 10 kbps
				break;
			}
			case 4:
			{
				out_mesh_encoder[4] = std::make_shared<DracoTranscoderExtra>();
				out_mesh_encoder[4]->setQuality(MeshTranscoder::quality::MID); // 9 bits
				in_textures_decoder[4] = std::make_shared<GPUImageTranscoder>();
				out_textures_encoder[4] = std::make_shared<GPUVideoTranscoder>(true, false);
				out_textures_encoder[4]->setQuality(ImageTranscoder::quality::MID); // hevc 15 kbps
				break;
			}
			case 5:
			{
				out_mesh_encoder[5] = std::make_shared<DracoTranscoderExtra>();
				out_mesh_encoder[5]->setQuality(MeshTranscoder::quality::MID_HIGH); // 10 bits
				in_textures_decoder[5] = std::make_shared<GPUImageTranscoder>();
				out_textures_encoder[5] = std::make_shared<GPUVideoTranscoder>(true, false);
				out_textures_encoder[5]->setQuality(ImageTranscoder::quality::HIGH); // hevc 20 kbps
				break;
			}
#endif
			} // e.o. switch
		}
		// Allios an eite xrisimopoieitai kai yparxei stin profiles, eite an den xrisimopoieitai kai den yparxei stin profiles, min kaneis tipota.
	}
}

void printMessageReceived()
{
	std::cout
		<< "*********************************************************\n"
		<< "* ********** CONFIGURATION MESSAGE RECEIVED! ********** *\n"
		<< "*   *************************************************   *\n"
		<< "*     *********************************************     *\n"
		<< "*       *****************************************       *\n"
		<< "*         *************************************         *\n"
		<< "*           *********************************           *\n"
		<< "*             *****************************             *\n"
		<< "*               *************************               *\n"
		<< "*                 *********************                 *\n"
		<< "*                   *****************                   *\n"
		<< "*                      ***********                      *\n"
		<< "*                         *****                         *\n"
		<< "*                                                       *\n"	
		<< "*********************************************************\n"
	<< std::endl;
}

/////// MAIN

int main(int argc, char* argv[])
{
	std::cout << "TRANSCODER ON! (" << VERSION << ")\n" << std::endl;
	
	// Local vars declerations.
	
	std::string vdu_uuid;
	std::shared_ptr<networking_kafka_consumer> input_broker;
	std::shared_ptr<networking_kafka_producer> send_broker[NUMBER_OF_PROFILES];
	std::shared_ptr<networking_kafka_producer> metrics_broker;
	bool conf_arrived = false;
	std::mutex profiles_copy_mutex;
	std::vector<int> profiles_copy;
	StopWatch sw_metrics;
	StopWatch sw_update;
	StopWatch sw_polling;
	std::vector<char> input_buffer;
	uint64_t counter = 0;
	uint64_t counter_at_last_metrics_update = 0;
	uint64_t metrics_counter = 0;
	float total_transcoding_time_ms_since_last_metrics_update = 0;
	
	set_passthrough(); // Must be called to enable usage of passthrough components. Moreover, it's source code MUST be updated if we change source specs !!! (Check it's definition)
	
	// Parsing arguments.
	
	if (argc == 2)
	{	
		rapidjson::Document d;
		d.Parse(argv[1]);
		if (!d.IsObject())
			goto abort;
		
		if (
			d.HasMember(VDU_UUID_FIELDNAME)
		)
		{
			if (d[VDU_UUID_FIELDNAME].IsInt())
				vdu_uuid = std::to_string(d[VDU_UUID_FIELDNAME].GetInt());
			else
				vdu_uuid = d[VDU_UUID_FIELDNAME].GetString();
		}
		else
		{
			std::cout << "NO " << VDU_UUID_FIELDNAME <<  " FOUND! IT NEEDS A UNIQUE IDENTIFIER, ABORTING...\n" << std::endl;
			goto abort;
		}

		std::string input_broker_ip;
		std::string input_broker_port;
		std::string input_broker_topic;
		
		if (
			d.HasMember("input_broker_ip") &&
			d.HasMember("input_broker_port") &&
			d.HasMember("input_broker_topic")
		)
		{
			input_broker_ip = d["input_broker_ip"].GetString();
			
			if (d["input_broker_port"].IsInt())
				input_broker_port = std::to_string(d["input_broker_port"].GetInt());
			else
				input_broker_port = d["input_broker_port"].GetString();
			
			input_broker_topic = d["input_broker_topic"].GetString();
		}
		else
		{
			std::cout << "NO STARTING INPUT-BROKER CONNECTION INFORMATION FOUND! WAITING TO ARRIVE...\n" << std::endl;
			
			for (;;)
			{
				std::ifstream input1(string(CONF_PATH) + string(INPUT_BROKER_IP_FILENAME), std::ios::in);
				std::ifstream input2(string(CONF_PATH) + string(INPUT_BROKER_PORT_FILENAME), std::ios::in);
				std::ifstream input3(string(CONF_PATH) + string(INPUT_BROKER_TOPIC_FILENAME), std::ios::in);
				
				if (input1.good() && input2.good() && input3.good())
				{
					std::getline(input1, input_broker_ip);
					std::getline(input2, input_broker_port);
					std::getline(input3, input_broker_topic);
					
					break;
				}
				
				usleep(333333); // Poll file every 1/3 sec.
			}
			
			std::cout << "INPUT-BROKER CONNECTION INFORMATION ARRIVED!\n" << std::endl;
		}
		
		input_broker = std::make_shared<networking_kafka_consumer>(input_broker_ip + ":" + input_broker_port, input_broker_topic + ":0"); // :0 means patrition number = 0
		
		std::string send_broker_ip;
		std::string send_broker_port;
		
		if (
			d.HasMember("send_broker_ip") &&
			d.HasMember("send_broker_port")
		)
		{
			send_broker_ip = d["send_broker_ip"].GetString();
			
			if (d["send_broker_port"].IsInt())
				send_broker_port = std::to_string(d["send_broker_port"].GetInt());
			else
				send_broker_port = d["send_broker_port"].GetString();
		}
		else
		{
			std::cout << "NO STARTING SEND-BROKER CONNECTION INFORMATION FOUND! WAITING TO ARRIVE...\n" << std::endl;
			
			for (;;)
			{
				std::ifstream input1(string(CONF_PATH) + string(SEND_BROKER_IP_FILENAME), std::ios::in);
				std::ifstream input2(string(CONF_PATH) + string(SEND_BROKER_PORT_FILENAME), std::ios::in);
				
				if (input1.good() && input2.good())
				{
					std::getline(input1, send_broker_ip);
					std::getline(input2, send_broker_port);
					
					break;
				}
				
				usleep(333333); // Poll file every 1/3 sec.
			}
			
			std::cout << "SEND-BROKER CONNECTION INFORMATION ARRIVED!\n" << std::endl;
		}
		
		for (int i = 0; i < NUMBER_OF_PROFILES; i++)
			send_broker[i] = std::make_shared<networking_kafka_producer>(send_broker_ip + ":" + send_broker_port, vdu_uuid + "_profile_" + std::to_string(i));
		
		if (
			d.HasMember("produce_profiles")
		)
		{
			rapidjson::Value& a = d["produce_profiles"];
			profiles.resize(a.Size());
			for (int i = 0; i < profiles.size(); i++)
				profiles[i] = a[i].GetInt();
			
			set_codecs_for_profiles();
		}
		else
		{
			std::cout << "NO STARTING PRODUCE PROFILES FOUND! FALLBACK TO DEFAULT SETTINGS...\n" << std::endl;
		}
		
		std::string metrics_broker_ip;
		std::string metrics_broker_port;
		
		if (
			d.HasMember("metrics_broker_ip") &&
			d.HasMember("metrics_broker_port")
		)
		{
			metrics_broker_ip = d["metrics_broker_ip"].GetString();
			
			if (d["metrics_broker_port"].IsInt())
				metrics_broker_port = std::to_string(d["metrics_broker_port"].GetInt());
			else
				metrics_broker_port = d["metrics_broker_port"].GetString();
		}
		else
		{
			std::cout << "NO STARTING METRICS-BROKER CONNECTION INFORMATION FOUND! WAITING TO ARRIVE...\n" << std::endl;
			
			for (;;)
			{
				std::ifstream input1(string(CONF_PATH) + string(METRICS_BROKER_IP_FILENAME), std::ios::in);
				std::ifstream input2(string(CONF_PATH) + string(METRICS_BROKER_PORT_FILENAME), std::ios::in);
				
				if (input1.good() && input2.good())
				{
					std::getline(input1, metrics_broker_ip);
					std::getline(input2, metrics_broker_port);
					
					break;
				}
				
				usleep(333333); // Poll file every 1/3 sec.
			}
			
			std::cout << "METRICS-BROKER CONNECTION INFORMATION ARRIVED!\n" << std::endl;
		}
		
		metrics_broker = std::make_shared<networking_kafka_producer>(metrics_broker_ip + ":" + metrics_broker_port, vdu_uuid + "_metrics");
	}
	else
	abort: {
		std::cout << "BAD INPUT ARGUMENTS! ARGS MUST BE A STRINGIFIED SERIALIZATION OF A JSON OBJECT IN THE FORM OF: " << ARGS_EXAMPLE << std::endl;
		
		return 1; // Failed, EXIT!
	}
	
	// Folder-watch callback setting.
	
	if(boost::filesystem::exists(CONF_PATH)) // If conf folder exists. It is checked only once, creating the folder afterwards has no effect.
	{
		wd::watch(CONF_PATH, [&profiles_copy_mutex, &profiles_copy, &conf_arrived](const boost::filesystem::path path)
		{
			std::ifstream input(string(CONF_PATH) + string(PRODUCE_PROFILES_FILENAME), std::ios::in);

			if(input.good()) // If a file exists and its stream created successfully.
			{
				std::lock_guard<std::mutex> lg(profiles_copy_mutex); // Watchdog lib runs callbacks on a different thread. Thus, it would be unsafe to have it work on the actual profiles vector.

				string text;
				std::getline(input, text);
				string temp = "{\"key\":" + text + "}";
				rapidjson::Document d;
				d.Parse(temp.c_str());
				if (d.IsObject() && d.HasMember("key"))
				{
					rapidjson::Value& a = d["key"];
					profiles_copy.resize(a.Size());
					for (int i = 0; i < profiles_copy.size(); i++)
						profiles_copy[i] = a[i].GetInt();

					conf_arrived = true;
				}
			}

			input.close();
		});
	}
	else
	{
		std::cout << "NO CONF FOLDER FOUND! WILL NOT WATCH IT FOR COMMANDS...\n" << std::endl;
	}
	
	// Send an "I'm allive" message to metrics broker.
	
	std::cout << "WAITING FRAMES TO TRANSCODE...\n" << std::endl;
	if (metrics_broker)
	{
		rapidjson::Document doc;
		doc.SetObject();
		rapidjson::Document::AllocatorType& allocator = doc.GetAllocator();
		
		rapidjson::Value _vdu_uuid; _vdu_uuid = rapidjson::StringRef(vdu_uuid.c_str());
		doc.AddMember("vdu_uuid", _vdu_uuid, allocator);
		
		rapidjson::Value _transcoder_engine; _transcoder_engine = VERSION;
		doc.AddMember("transcoder_engine", _transcoder_engine, allocator);
		
		rapidjson::Value _metrics_message_no; _metrics_message_no = metrics_counter;
		doc.AddMember("metrics_message_no", _metrics_message_no, allocator);
		
		rapidjson::StringBuffer metrics_strbuf;
		rapidjson::Writer<rapidjson::StringBuffer> metrics_writer(metrics_strbuf);
		doc.Accept(metrics_writer);
		std::vector<char> metrics_buffer(metrics_strbuf.GetString(), metrics_strbuf.GetString() + strlen(metrics_strbuf.GetString()));
		metrics_broker->send(metrics_buffer, metrics_buffer.size());
	}
	
	// Start transcoding.
	
	for (;;) // *** MAIN LOOP ***
	{
		sw_polling.Restart();
		
		if(input_broker->poll_receive(input_buffer)) // Poll network.
		{
			sw_metrics.Restart(); // Processing times appended to frames include the time needed for all the higher-priority qualities to be produced.
			counter++;
			int no_of_profiles_produced = 0;
			size_t output_data_bytes = 0;
			size_t send_bytes[NUMBER_OF_PROFILES];
			uint64_t processing_time[NUMBER_OF_PROFILES];
			std::vector<char> output_buffer[NUMBER_OF_PROFILES];
			TranStruct transtruct[NUMBER_OF_PROFILES];
			TranStats transtats[NUMBER_OF_PROFILES];
			bool made[NUMBER_OF_PROFILES] = {/*all false*/};

			// Apply new settings if arrived.

			if (conf_arrived)
			{
				std::lock_guard<std::mutex> lg(profiles_copy_mutex); // Safely retrieve new settings.
				printMessageReceived();
				profiles = profiles_copy;
				conf_arrived = false;
				set_codecs_for_profiles();
			}

			// Make input buffer and the passthrougth quality.

#ifdef ENABLE_PASSTHROUGH
			send_bytes[0] = input_buffer.size();
			output_data_bytes += send_bytes[0];
			processing_time[0] = sw_metrics.ElapsedUs();
			memcpy(input_buffer.data(), &processing_time[0], sizeof(uint64_t)); // Put this profile's processing time in the beginning.
				send_broker[0]->send(input_buffer, input_buffer.size()); // Send the buffer.
			made[0] = true;
			no_of_profiles_produced++;
#endif
			input_buffer.erase(input_buffer.begin(), input_buffer.begin() + sizeof(uint64_t)); // Remove the appended timestamp to return input buffer at its typical form for deserialization.
			transtruct[0].deserialize(input_buffer, transtats[0], in_textures_decoder[0], in_mesh_decoder, false, false, false); // Deserialize passthrough without decompress to keep the compressed components.

			// Make all other qualities.

			for(int i = 0; i < profiles.size(); i++) // For all profiles to make...
			{
				// Skipping of invalid and unnecessary operations has been achieved by removing such options from the profiles vector in clean_profiles() called once every CNO update in set_codecs_for_profiles().

				TranStruct* copy_its_mesh = nullptr;
				TranStruct* copy_its_textures = nullptr;

				// ...search if you can use an allready made component.

				for(int j = 0; j < NUMBER_OF_PROFILES && (copy_its_mesh == nullptr || copy_its_textures == nullptr); j++) 
				{
					if (made[j] && out_mesh_encoder[j]->getType() == out_mesh_encoder[profiles[i]]->getType() && out_mesh_encoder[j]->getQuality() == out_mesh_encoder[profiles[i]]->getQuality())
						copy_its_mesh = &transtruct[j];

					if (made[j] && out_textures_encoder[j]->getType() == out_textures_encoder[profiles[i]]->getType() && out_textures_encoder[j]->getProcessingUnit() == out_textures_encoder[profiles[i]]->getProcessingUnit() && out_textures_encoder[j]->getQuality() == out_textures_encoder[profiles[i]]->getQuality())
						copy_its_textures = &transtruct[j];
				}

				// Deserialize.

				transtruct[profiles[i]].deserialize(
						input_buffer,
						transtats[profiles[i]],
						in_textures_decoder[profiles[i]],
						in_mesh_decoder,
						copy_its_textures == nullptr && out_textures_encoder[profiles[i]]->getType() == images_comp_type::VIDEO && out_textures_encoder[profiles[i]]->getProcessingUnit() == images_processing_unit::GPU_CUDA ? true : false,
						copy_its_mesh == nullptr,
						copy_its_textures == nullptr
				);

				// Copy common components.

				if (copy_its_mesh)
					transtruct[profiles[i]].copyMeshFrom(*copy_its_mesh);

				if (copy_its_textures)
					transtruct[profiles[i]].copyTexturesFrom(*copy_its_textures);

				// Serialize.

				transtruct[profiles[i]].serialize(
						output_buffer[profiles[i]],
						transtats[profiles[i]],
						out_textures_encoder[profiles[i]],
						out_mesh_encoder[profiles[i]],
						copy_its_mesh == nullptr,
						copy_its_textures == nullptr
				);

				// Send. 

				output_buffer[profiles[i]].insert(output_buffer[profiles[i]].begin(), sizeof(uint64_t), 0); // Make place (insert zeros) at the begining of the buffer for the outer timestamp.
				send_bytes[profiles[i]] = output_buffer[profiles[i]].size();
				output_data_bytes += send_bytes[profiles[i]];
				processing_time[profiles[i]] = sw_metrics.ElapsedUs();
				memcpy(output_buffer[profiles[i]].data(), &processing_time[profiles[i]], sizeof(uint64_t)); // Append the timestamp.
					send_broker[profiles[i]]->send(output_buffer[profiles[i]], output_buffer[profiles[i]].size()); // Send the buffer.
				made[profiles[i]] = true;
				no_of_profiles_produced++;
			}
			uint64_t total_transcoding_time = sw_metrics.ElapsedUs();
			total_transcoding_time_ms_since_last_metrics_update += total_transcoding_time * 0.001f;

			uint64_t ms_since_last_metrics_update = sw_update.ElapsedMs();
			if (ms_since_last_metrics_update >= METRICS_UPDATE_MS)
			{
				sw_update.Restart();
				metrics_counter++;

				// Construct metric variables.

				std::string produce_profiles = "[0";
				for (int i = 0; i < profiles.size(); i++)
				{
					produce_profiles += ",";
					produce_profiles += std::to_string(profiles[i]);
				}
				produce_profiles += "]";
				#ifndef ENABLE_PASSTHROUGH // Erase "0," from the string.
					if(no_of_profiles_produced > 0) produce_profiles.erase(1, 2);
					else produce_profiles.erase(1, 1);
				#endif

				float working_fps = (counter - counter_at_last_metrics_update) / (0.001f * ms_since_last_metrics_update);
				float total_transcoding_time_ms = total_transcoding_time * 0.001f;
				
				// To theoretic_load_percentage einai average load ton frames pou epeksergasatikan entos tou METRICS_UPDATE_MS interval.
				float theoretic_load_percentage = (total_transcoding_time_ms_since_last_metrics_update * working_fps) / (10.0f * (counter - counter_at_last_metrics_update));
				
				int input_data_bytes = input_buffer.size();
				std::string input_mesh_codec = EnumToStr::mesh_codec_type(in_mesh_decoder->getType());
				int no_of_input_textures = transtruct[0].nImages;

#ifdef PRINT_METRICS_CONSOLE
				std::cout
				<< "==================== METRICS ====================\n"
				<< "vdu unique id             : " << vdu_uuid << "\n"
				<< "transcoder engine         : " << VERSION << "\n"
				<< "metrics message no        : " << metrics_counter << "\n"		
				<< "metrics interval ms       : " << ms_since_last_metrics_update << "\n"	
				<< "frame count               : " << counter << "\n"
				<< "produce profiles          : " << produce_profiles << "\n"
				<< "working fps               : " << working_fps << "\n"
				<< "total transcoding time ms : " << total_transcoding_time_ms << "\n"
				<< "theoretic load percentage : " << theoretic_load_percentage << "\n"
				<< "input data bytes          : " << input_data_bytes << "\n"
				<< "output data bytes         : " << output_data_bytes << "\n"
				<< "input mesh codec          : " << input_mesh_codec << "\n"
				<< "no of input textures      : " << no_of_input_textures << "\n"
				<< std::endl;
#endif
				if (metrics_broker)
				{
					rapidjson::Document doc;
					doc.SetObject();
					rapidjson::Document::AllocatorType& allocator = doc.GetAllocator();

					rapidjson::Value _vdu_uuid; _vdu_uuid = rapidjson::StringRef(vdu_uuid.c_str());
					doc.AddMember("vdu_uuid", _vdu_uuid, allocator);

					rapidjson::Value _transcoder_engine; _transcoder_engine = VERSION;
					doc.AddMember("transcoder_engine", _transcoder_engine, allocator);

					rapidjson::Value _metrics_message_no; _metrics_message_no = metrics_counter;
					doc.AddMember("metrics_message_no", _metrics_message_no, allocator);
					
					rapidjson::Value _metrics_interval_ms; _metrics_interval_ms = ms_since_last_metrics_update;
					doc.AddMember("metrics_interval_ms", _metrics_interval_ms, allocator);
					
					rapidjson::Value _frame_count; _frame_count = counter;
					doc.AddMember("frame_count", _frame_count, allocator);

					rapidjson::Value _produce_profiles; _produce_profiles = rapidjson::StringRef(produce_profiles.c_str());
					doc.AddMember("produce_profiles", _produce_profiles, allocator);

					rapidjson::Value _working_fps; _working_fps = working_fps;
					doc.AddMember("working_fps", _working_fps, allocator);

					rapidjson::Value _total_transcoding_time_ms; _total_transcoding_time_ms = total_transcoding_time_ms;
					doc.AddMember("total_transcoding_time_ms", _total_transcoding_time_ms, allocator);

					rapidjson::Value _theoretic_load_percentage; _theoretic_load_percentage = theoretic_load_percentage;
					doc.AddMember("theoretic_load_percentage", _theoretic_load_percentage, allocator);

					rapidjson::Value _input_data_bytes; _input_data_bytes = input_data_bytes;
					doc.AddMember("input_data_bytes", _input_data_bytes, allocator);

					rapidjson::Value _output_data_bytes; _output_data_bytes = output_data_bytes;
					doc.AddMember("output_data_bytes", _output_data_bytes, allocator);

					rapidjson::Value _input_mesh_codec; _input_mesh_codec = rapidjson::StringRef(input_mesh_codec.c_str());
					doc.AddMember("input_mesh_codec", _input_mesh_codec, allocator);

					rapidjson::Value _no_of_input_textures; _no_of_input_textures = no_of_input_textures;
					doc.AddMember("no_of_input_textures", _no_of_input_textures, allocator);

					rapidjson::StringBuffer metrics_strbuf;
					rapidjson::Writer<rapidjson::StringBuffer> metrics_writer(metrics_strbuf);
					doc.Accept(metrics_writer);
					std::vector<char> metrics_buffer(metrics_strbuf.GetString(), metrics_strbuf.GetString() + strlen(metrics_strbuf.GetString()));
					metrics_broker->send(metrics_buffer, metrics_buffer.size()); // Send metrics.
				}
				counter_at_last_metrics_update = counter;
				total_transcoding_time_ms_since_last_metrics_update = 0;
			} // e.o. metrics update
		} // e.o. frame process
		
		// Cap the maximum network polling rate to avoid excecive CPU load when idling.
		
		int64_t needs_to_sleep_more_us = (1000000.0 / CAP_NETWORK_POLLING_RATE_HZ) - sw_polling.ElapsedUs();
		if (needs_to_sleep_more_us > 0) usleep(needs_to_sleep_more_us);
		
	} // e.o. MAIN LOOP
	
} // e.o. main