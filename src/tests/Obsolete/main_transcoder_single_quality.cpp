/**
	main_transcoder_single_quality.cpp

	A working 5G-Media UC1 transcoder.

	@author Petros Drakoulis
 
	Notes: The GPU version requires host to have at least the nVidia 396.54 driver installed.
 
	How to compile the CPU-only version:
	1) Comment-in the #define USE_GPU
	2) Remove these libraries from linker:
	/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/lib/linux/x86_64/libfreeimage.a
	/usr/local/cuda/lib64/libcudart.so
	/usr/local/cuda/lib64/libnppicc.so
	/usr/local/cuda/lib64/libnppc.so
	/usr/local/cuda/lib64/libnppicom.so
	/usr/local/cuda/lib64/libnppig.so
	/usr/local/cuda/lib64/libnppisu.so
	../NvPipe/libNvPipe.so
	3) Remove these headers and sources from project:
	GPUImageTranscoder
	GPUVideoTranscoder
	NppJpegCoder
*/

#define USE_GPU
#define PRINT_METRICS_CONSOLE
#define METRICS_UPDATE_MS 1000


#include <vector>
#include <fstream>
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
#include "trans_net_mod.h"
#include "EnumToStr.h"
#include "rapidjson/document.h"
#include "rapidjson/writer.h"
#include "rapidjson/stringbuffer.h"
#include "networking_kafka_producer.h"

#ifdef USE_GPU
const char VERSION[] = "v2.7.2-GPU";
const char ARGS_EXAMPLE[] = "{\"gpu_node\":\"1\",\"textures_codec\":\"2\",\"quality\":\"4\",\"metrics_broker_ip\":\"0.0.0.0\",\"metrics_broker_port\":\"32768\",\"metrics_broker_topic\":\"name\"}";
#else
const char VERSION[] = "v2.7.2-CPU";
const char ARGS_EXAMPLE[] = "{\"gpu_node\":\"0\",\"textures_codec\":\"0\",\"quality\":\"4\",\"metrics_broker_ip\":\"0.0.0.0\",\"metrics_broker_port\":\"32768\",\"metrics_broker_topic\":\"name\"}";
#endif

int main(int argc, char* argv[])
{
	std::cout << "TRANSCODER ON! (" << VERSION << ")\n" << std::endl;
	
	std::shared_ptr<MeshTranscoder> in_mesh_decoder; // Automatically initialized in TranStruct.
	std::shared_ptr<MeshTranscoder> out_mesh_encoder = std::make_shared<DracoTranscoderExtra>(); // All profiles use Draco.
	std::shared_ptr<ImageTranscoder> in_textures_decoder;
	std::shared_ptr<ImageTranscoder> out_textures_encoder;
	std::shared_ptr<networking_kafka_producer> metrics_broker;
	int textures_codec = 0; // Default
	int quality = 4; // Default
	
	if (argc == 2)
	{
		rapidjson::Document d;
		d.Parse(argv[1]);
		
		if (
			d.HasMember("textures_codec") &&
			d.HasMember("quality")
		)
		{
			textures_codec = std::stoi(d["textures_codec"].GetString());
			quality = std::stoi(d["quality"].GetString());	
#ifndef USE_GPU
			textures_codec = 0;
#endif
		}
		else
		{
			std::cout << "NO CODEC & QUALITY PREDEFINED SETTINGS FOUND! FALLBACK TO DEFAULT SETTINGS...\n" << std::endl;
		}
		
		if (
			d.HasMember("metrics_broker_ip") &&
			d.HasMember("metrics_broker_port") &&
			d.HasMember("metrics_broker_topic")
		)
		{
			std::string metrics_broker_ip;
			std::string metrics_broker_port;
			std::string metrics_broker_topic;
			metrics_broker_ip = d["metrics_broker_ip"].GetString();
			metrics_broker_port = d["metrics_broker_port"].GetString();
			metrics_broker_topic = d["metrics_broker_topic"].GetString();
			
			metrics_broker = std::make_shared<networking_kafka_producer>(metrics_broker_ip + ":" + metrics_broker_port, metrics_broker_topic);
		}
		else
		{
			std::cout << "NO METRICS-BROKER CONNECTION INFORMATION FOUND! WILL NOT SEND METRICS...\n" << std::endl;
		}
		
		switch (textures_codec)
		{
		case 0:
			in_textures_decoder = std::make_shared<CPUImageTranscoder>();
			out_textures_encoder = in_textures_decoder; // No need to make a seperate encoder.
			break;
		case 1:
#ifdef USE_GPU
			in_textures_decoder = std::make_shared<GPUImageTranscoder>();
			out_textures_encoder = in_textures_decoder; // No need to make a seperate encoder.
#endif
			break;
		case 2:
#ifdef USE_GPU
			in_textures_decoder = std::make_shared<GPUImageTranscoder>();
			out_textures_encoder = std::make_shared<GPUVideoTranscoder>(true, false);
#endif
			break;
		default:
			std::cout << "ILLEGAL INPUT VALUE! \"textures_codec\" MUST BE IN [0: CPU_JPEG , 1: GPU_JPEG , 2: GPU_VIDEO].\n";
			goto abort;
		}
		
		switch (quality)
		{
		case 0:
			out_mesh_encoder->setQuality(MeshTranscoder::quality::VERY_LOW);
			out_textures_encoder->setQuality(ImageTranscoder::quality::VERY_LOW);
			break;
		case 1:
			out_mesh_encoder->setQuality(MeshTranscoder::quality::LOW);
			out_textures_encoder->setQuality(ImageTranscoder::quality::LOW);
			break;
		case 2:
			out_mesh_encoder->setQuality(MeshTranscoder::quality::MID);
			out_textures_encoder->setQuality(ImageTranscoder::quality::MID);
			break;
		case 3:
			out_mesh_encoder->setQuality(MeshTranscoder::quality::HIGH);
			out_textures_encoder->setQuality(ImageTranscoder::quality::HIGH);
			break;
		case 4:
			out_mesh_encoder->setQuality(MeshTranscoder::quality::VERY_HIGH);
			out_textures_encoder->setQuality(ImageTranscoder::quality::VERY_HIGH);
			break;
		default:
			std::cout << "ILLEGAL INPUT VALUE! \"quality\" MUST BE IN [0: VERY_LOW , 1: LOW , 2: MID , 3: HIGH , 4: VERY_HIGH].\n";
			goto abort;
		}
	}
	else
	abort: {
		std::cout << "BAD INPUT ARGUMENTS! ARGS MUST BE A STRINGIFIED SERIALIZATION OF A JSON OBJECT IN THE FORM OF: " << ARGS_EXAMPLE << std::endl;
		return 1; // Fail, exit!
	}

	trans_net::trans_net_mod netmod;

	netmod.on_config_received().subscribe
	([
		&out_mesh_encoder,
		&in_textures_decoder,
		&out_textures_encoder,
		&textures_codec,
		&quality
	](auto data)
	{	
		int cursor = 0;
		memcpy(&textures_codec, data->data() + cursor, sizeof(textures_codec));
		cursor += sizeof(textures_codec);
		memcpy(&quality, data->data() + cursor, sizeof(quality));
		cursor += sizeof(quality);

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
		<< "*  PAYLOAD:  " << textures_codec << "  " << quality << "                                       *\n"	
		<< "*********************************************************\n"
		<< std::endl;
		
#ifndef USE_GPU
		textures_codec = 0;
#endif
		switch (textures_codec)
		{
		case 0:
			in_textures_decoder = std::make_shared<CPUImageTranscoder>();
			out_textures_encoder = in_textures_decoder; // No need to make a seperate encoder.
			break;
		case 1:
#ifdef USE_GPU
			in_textures_decoder = std::make_shared<GPUImageTranscoder>();
			out_textures_encoder = in_textures_decoder; // No need to make a seperate encoder.
#endif
			break;
		case 2:
#ifdef USE_GPU
			in_textures_decoder = std::make_shared<GPUImageTranscoder>();
			out_textures_encoder = std::make_shared<GPUVideoTranscoder>(true, false);
#endif
			break;
		default:
			std::cout << "BAD CONFIGURATION MESSAGE!\n";
		}
		
		switch (quality)
		{
		case 0:
			out_mesh_encoder->setQuality(MeshTranscoder::quality::VERY_LOW);
			out_textures_encoder->setQuality(ImageTranscoder::quality::VERY_LOW);
			break;
		case 1:
			out_mesh_encoder->setQuality(MeshTranscoder::quality::LOW);
			out_textures_encoder->setQuality(ImageTranscoder::quality::LOW);
			break;
		case 2:
			out_mesh_encoder->setQuality(MeshTranscoder::quality::MID);
			out_textures_encoder->setQuality(ImageTranscoder::quality::MID);
			break;
		case 3:
			out_mesh_encoder->setQuality(MeshTranscoder::quality::HIGH);
			out_textures_encoder->setQuality(ImageTranscoder::quality::HIGH);
			break;
		case 4:
			out_mesh_encoder->setQuality(MeshTranscoder::quality::VERY_HIGH);
			out_textures_encoder->setQuality(ImageTranscoder::quality::VERY_HIGH);
			break;
		default:
			std::cout << "BAD CONFIGURATION MESSAGE!\n";
		}
	});

	StopWatch sw_metrics;
	uint64_t counter = 0;
	uint64_t counter_at_last_gui_update = 0;
	
	netmod.on_data_received().subscribe
	([
		&netmod,
		&in_mesh_decoder,
		&out_mesh_encoder,
		&in_textures_decoder,
		&out_textures_encoder,
		&sw_metrics,
		&counter,
		&counter_at_last_gui_update,
		&metrics_broker
	](auto data)
	{
		if (out_mesh_encoder && out_textures_encoder) // If objects have been successfully initialized.
		{
			counter++;
		uint64_t total_trans_time = sw_metrics.ElapsedUs();
			std::vector<char> working_buffer(data->size() - sizeof(uint64_t));
			memcpy(working_buffer.data(), data->data() + sizeof(uint64_t), working_buffer.size());
			
			TranStruct transtruct;
			TranStats stats;
			transtruct.deserialize(working_buffer, stats, in_textures_decoder, in_mesh_decoder, out_textures_encoder->getType() == images_comp_type::VIDEO ? true : false);
			transtruct.serialize(working_buffer, stats, out_textures_encoder, out_mesh_encoder);

			std::shared_ptr<vector<char>> outbuffer = std::make_shared<vector<char>>(working_buffer.size() + sizeof(int64_t));
			memcpy(outbuffer->data() + sizeof(int64_t), working_buffer.data(), working_buffer.size());
		total_trans_time = sw_metrics.ElapsedUs() - total_trans_time;
			memcpy(outbuffer->data(), &total_trans_time, sizeof(int64_t));
			
			netmod.send_data_async(outbuffer);
			
			if (sw_metrics.ElapsedMs() >= METRICS_UPDATE_MS)
			{
				sw_metrics.Restart();

				int64_t	total_image_encoding_time = 0;
				int64_t total_image_decoding_time = 0;
				int32_t	total_image_compressed_size = 0;
				int32_t total_image_compressed_npix = 0;
				const int gcc_sucks = transtruct.nImages;
				for (int i = 0; i < gcc_sucks; i++)
				{
					total_image_encoding_time += stats.image_encoding_time[i];
					total_image_decoding_time += stats.image_decoding_time[i];
					total_image_compressed_size += stats.image_compressed_size[i];
					total_image_compressed_npix += stats.image_compressed_npix[i];
				}

				#ifdef PRINT_METRICS_CONSOLE
				std::cout
				<< "=====================overview=====================\n"
				<< "transcoder engine         : " << VERSION << "\n"	
				<< "frame count               : " << counter << "\n"
				<< "working f.p.s.            : " << (counter - counter_at_last_gui_update) / (0.001 * METRICS_UPDATE_MS) << "\n"
				<< "total transcoding time ms : " << total_trans_time * 0.001 << "\n"
				<< "theoretic load %          : " << 100 * ((counter - counter_at_last_gui_update) / (0.001 * METRICS_UPDATE_MS)) / (1000000.0 / total_trans_time) << "\n"
				<< "input data bytes          : " << data->size() << "\n"
				<< "output data bytes         : " << outbuffer->size() << "\n"
				<< " --------------------details---------------------\n"
				<< "input mesh codec          : " << EnumToStr::mesh_codec_type(in_mesh_decoder->getType()) << "\n"
				<< "    decoding time ms      : " << stats.mesh_decoding_time * 0.001 << "\n"
				<< "output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_encoder->getType()) << "\n"
				<< "    quality               : " << EnumToStr::quality(out_mesh_encoder->getQuality()) << "\n"
				<< "    number of vertices    : " << transtruct.nV << "\n"
				<< "    bits per vertex       : " << stats.mesh_compressed_bpv << "\n"
				<< "    encoding time ms      : " << stats.mesh_encoding_time * 0.001 << "\n"
				<< "    size bytes            : " << stats.mesh_compressed_size << "\n"	
				<< "no of input textures      : " << transtruct.nImages << "\n"
				<< "    processing unit       : " << EnumToStr::images_processing_unit(in_textures_decoder->getProcessingUnit()) << "\n"
				<< "    decoding time ms      : " << total_image_decoding_time * 0.001 << "\n" 
				<< "output textures type      : " << EnumToStr::images_comp_type(out_textures_encoder->getType()) << "\n"
				<< "    processing unit       : " << EnumToStr::images_processing_unit(out_textures_encoder->getProcessingUnit()) << "\n"
				<< "    quality               : " << EnumToStr::quality(out_textures_encoder->getQuality()) << "\n"
				<< "    width pixels          : " << transtruct.images_w << "\n"
				<< "    height pixels         : " << transtruct.images_h << "\n"
				<< "    bits per pixel        : " << 8.0 * total_image_compressed_size / total_image_compressed_npix << "\n"
				<< "    encoding time ms      : " << total_image_encoding_time * 0.001 << "\n"
				<< "    size bytes            : " << total_image_compressed_size << "\n"
				<< std::endl;
				#endif

				if (metrics_broker)
				{
					rapidjson::Document doc;
					doc.SetObject();
					rapidjson::Document::AllocatorType& allocator = doc.GetAllocator();
					
					rapidjson::Value transcoder_engine; transcoder_engine = VERSION;
					doc.AddMember("transcoder_engine", transcoder_engine, allocator);
					
					rapidjson::Value frame_count; frame_count = counter;
					doc.AddMember("frame_count", frame_count, allocator);
					
					rapidjson::Value working_fps; working_fps = (counter - counter_at_last_gui_update) / (0.001 * METRICS_UPDATE_MS);
					doc.AddMember("working_fps", working_fps, allocator);
					
					rapidjson::Value total_transcoding_time_ms; total_transcoding_time_ms = total_trans_time * 0.001;
					doc.AddMember("total_transcoding_time_ms", total_transcoding_time_ms, allocator);
					
					rapidjson::Value theoretic_load_percentage; theoretic_load_percentage = 100 * ((counter - counter_at_last_gui_update) / (0.001 * METRICS_UPDATE_MS)) / (1000000.0 / total_trans_time);
					doc.AddMember("theoretic_load_percentage", theoretic_load_percentage, allocator);
					
					rapidjson::Value input_data_bytes; input_data_bytes = data->size();
					doc.AddMember("input_data_bytes", input_data_bytes, allocator);
					
					rapidjson::Value output_data_bytes; output_data_bytes = outbuffer->size();
					doc.AddMember("output_data_bytes", output_data_bytes, allocator);
					
					rapidjson::Value input_mesh_codec; input_mesh_codec.SetString(rapidjson::StringRef(EnumToStr::mesh_codec_type(in_mesh_decoder->getType()).c_str()));
					doc.AddMember("input_mesh_codec", input_mesh_codec, allocator);
					
					rapidjson::Value input_mesh_decoding_time_ms; input_mesh_decoding_time_ms = stats.mesh_decoding_time * 0.001;
					doc.AddMember("input_mesh_decoding_time_ms", input_mesh_decoding_time_ms, allocator);
					
					rapidjson::Value output_mesh_codec; output_mesh_codec.SetString(rapidjson::StringRef(EnumToStr::mesh_codec_type(out_mesh_encoder->getType()).c_str()));
					doc.AddMember("output_mesh_codec", output_mesh_codec, allocator);
					
					rapidjson::Value output_mesh_quality; output_mesh_quality.SetString(rapidjson::StringRef(EnumToStr::quality(out_mesh_encoder->getQuality()).c_str()));
					doc.AddMember("output_mesh_quality", output_mesh_quality, allocator);
					
					rapidjson::Value output_mesh_number_of_vertices; output_mesh_number_of_vertices = transtruct.nV;
					doc.AddMember("output_mesh_number_of_vertices", output_mesh_number_of_vertices, allocator);
					
					rapidjson::Value output_mesh_bits_per_vertex; output_mesh_bits_per_vertex = stats.mesh_compressed_bpv;
					doc.AddMember("output_mesh_bits_per_vertex", output_mesh_bits_per_vertex, allocator);
					
					rapidjson::Value output_mesh_encoding_time_ms; output_mesh_encoding_time_ms = stats.mesh_encoding_time * 0.001;
					doc.AddMember("output_mesh_encoding_time_ms", output_mesh_encoding_time_ms, allocator);
					
					rapidjson::Value output_mesh_size_bytes; output_mesh_size_bytes = stats.mesh_compressed_size;
					doc.AddMember("output_mesh_size_bytes", output_mesh_size_bytes, allocator);
					
					rapidjson::Value no_of_input_textures; no_of_input_textures = transtruct.nImages;
					doc.AddMember("no_of_input_textures", no_of_input_textures, allocator);
					
					rapidjson::Value input_textures_processing_unit; input_textures_processing_unit.SetString(rapidjson::StringRef(EnumToStr::images_processing_unit(out_textures_encoder->getProcessingUnit()).c_str()));
					doc.AddMember("input_textures_processing_unit", input_textures_processing_unit, allocator);
					
					rapidjson::Value input_textures_decoding_time_ms; input_textures_decoding_time_ms = total_image_decoding_time * 0.001;
					doc.AddMember("input_textures_decoding_time_ms", input_textures_decoding_time_ms, allocator);
					
					rapidjson::Value output_textures_type; output_textures_type.SetString(rapidjson::StringRef(EnumToStr::images_comp_type(out_textures_encoder->getType()).c_str()));
					doc.AddMember("output_textures_type", output_textures_type, allocator);
					
					rapidjson::Value output_textures_processing_unit; output_textures_processing_unit.SetString(rapidjson::StringRef(EnumToStr::images_processing_unit(out_textures_encoder->getProcessingUnit()).c_str()));
					doc.AddMember("output_textures_processing_unit", output_textures_processing_unit, allocator);
					
					rapidjson::Value output_textures_quality; output_textures_quality.SetString(rapidjson::StringRef(EnumToStr::quality(out_textures_encoder->getQuality()).c_str()));
					doc.AddMember("output_textures_quality", output_textures_quality, allocator);
					
					rapidjson::Value output_textures_width_pixels; output_textures_width_pixels = transtruct.images_w;
					doc.AddMember("output_textures_width_pixels", output_textures_width_pixels, allocator);
					
					rapidjson::Value output_textures_height_pixels; output_textures_height_pixels = transtruct.images_h;
					doc.AddMember("output_textures_height_pixels", output_textures_height_pixels, allocator);
					
					rapidjson::Value output_textures_bits_per_pixel; output_textures_bits_per_pixel = 8.0 * total_image_compressed_size / total_image_compressed_npix;
					doc.AddMember("output_textures_bits_per_pixel", output_textures_bits_per_pixel, allocator);
					
					rapidjson::Value output_textures_encoding_time_ms; output_textures_encoding_time_ms = total_image_encoding_time * 0.001;
					doc.AddMember("output_textures_encoding_time_ms", output_textures_encoding_time_ms, allocator);
					
					rapidjson::Value output_textures_size_bytes; output_textures_size_bytes = total_image_compressed_size;
					doc.AddMember("output_textures_size_bytes", output_textures_size_bytes, allocator);
					
					rapidjson::StringBuffer metrics_strbuf;
					rapidjson::Writer<rapidjson::StringBuffer> metrics_writer(metrics_strbuf);
					doc.Accept(metrics_writer);
					std::vector<char> metrics_buffer(metrics_strbuf.GetString(), metrics_strbuf.GetString() + strlen(metrics_strbuf.GetString()));

					metrics_broker->send(metrics_buffer, metrics_buffer.size());
				}
				
				counter_at_last_gui_update = counter;
			}
		}
		else
			std::cout << "CODEC OBJECTS HAVE NOT BEEN INITIALIZED YET! WAITING...\n" << std::endl;
	});

	netmod.start_async();
	
	std::cout << "WAITING FRAMES TO TRANSCODE...\n" << std::endl;

	while (true)
	{
		netmod.run();
	}

	return 0;
}