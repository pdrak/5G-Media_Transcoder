/**
	main_transcoder_multiple_qualities.cpp

	A fully working transcoder.

	@author Petros Drakoulis
*/

#include <vector>
#include <fstream>
#include "CPUImageTranscoder.h"
#ifdef __linux__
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
#include "networking_kafka_producer.h"
#include "networking_kafka_consumer.h"

#define PRINT_STATS
#define GUI_UPDATE_MS 1000

const char VERSION[] = "2.6";

int main(int argc, char* argv[])
{
	std::cout << "TRANSCODER ON !!! (v" << VERSION << ")\n" << std::endl;

	std::string broker_ip_port = argv[1];

	trans_net::trans_net_mod netmod;
	networking_kafka_producer producer_1(broker_ip_port, "quality_1");
	networking_kafka_producer producer_2(broker_ip_port, "quality_2");
	networking_kafka_producer producer_3(broker_ip_port, "quality_3");
	networking_kafka_producer producer_4(broker_ip_port, "quality_4");
	networking_kafka_producer producer_5(broker_ip_port, "quality_5");
	
	std::shared_ptr<ImageTranscoder> in_image_transcoder = std::make_shared<CPUImageTranscoder>();
	std::shared_ptr<MeshTranscoder> in_mesh_transcoder;
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder_1 = std::make_shared<DracoTranscoderExtra>();
	out_mesh_transcoder_1->setQuality(MeshTranscoder::quality::LOW);
	std::shared_ptr<ImageTranscoder> image_transcoder_1 = std::make_shared<GPUImageTranscoder>();
	image_transcoder_1->setQuality(ImageTranscoder::quality::LOW);
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder_2 = std::make_shared<DracoTranscoderExtra>();
	out_mesh_transcoder_2->setQuality(MeshTranscoder::quality::MID);
	std::shared_ptr<ImageTranscoder> image_transcoder_2 = std::make_shared<GPUImageTranscoder>();
	image_transcoder_2->setQuality(ImageTranscoder::quality::MID);
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder_3 = std::make_shared<DracoTranscoderExtra>();
	out_mesh_transcoder_3->setQuality(MeshTranscoder::quality::MID_HIGH);
	std::shared_ptr<ImageTranscoder> image_transcoder_3 = std::make_shared<GPUImageTranscoder>();
	image_transcoder_3->setQuality(ImageTranscoder::quality::MID_HIGH);
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder_4 = std::make_shared<DracoTranscoderExtra>();
	out_mesh_transcoder_4->setQuality(MeshTranscoder::quality::HIGH);
	std::shared_ptr<ImageTranscoder> image_transcoder_4 = std::make_shared<GPUImageTranscoder>();
	image_transcoder_4->setQuality(ImageTranscoder::quality::HIGH);
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder_5 = std::make_shared<DracoTranscoderExtra>();
	out_mesh_transcoder_5->setQuality(MeshTranscoder::quality::ULTRA);
	std::shared_ptr<ImageTranscoder> image_transcoder_5 = std::make_shared<GPUImageTranscoder>();
	image_transcoder_5->setQuality(ImageTranscoder::quality::ULTRA);

	StopWatch timer;
	uint64_t counter = 0;
	uint64_t counter_at_last_gui_update = 0;

	netmod.on_data_received().subscribe
	([
		&in_image_transcoder,
		&in_mesh_transcoder,
		&producer_1,
		&out_mesh_transcoder_1,
		&image_transcoder_1,
		&producer_2,
		&out_mesh_transcoder_2,
		&image_transcoder_2,
		&producer_3,
		&out_mesh_transcoder_3,
		&image_transcoder_3,
		&producer_4,
		&out_mesh_transcoder_4,
		&image_transcoder_4,
		&producer_5,
		&out_mesh_transcoder_5,
		&image_transcoder_5,
		&timer,
		&netmod,
		&counter,
		&counter_at_last_gui_update
	](auto data)
	{
			counter++;
			uint32_t total_send_size = 0;
			uint64_t total_transcoding_time = timer.ElapsedUs();

			// Transcode.
			
			TranStruct deserializer;
			TranStats stats_deserializer;
			std::vector<char> framebuffer_deserializer(data->size() - sizeof(long long));
			memcpy(framebuffer_deserializer.data(), data->data() + sizeof(long long), framebuffer_deserializer.size());
			deserializer.deserialize(framebuffer_deserializer, stats_deserializer, in_image_transcoder, in_mesh_transcoder, false);
			
			TranStruct q1_serializer(deserializer);
			TranStats stats_q1;
			std::vector<char> framebuffer_q1;
			q1_serializer.serialize(framebuffer_q1, stats_q1, image_transcoder_1, out_mesh_transcoder_1);
			framebuffer_q1.insert(framebuffer_q1.begin(), sizeof(long long), 0);

			TranStruct q2_serializer(deserializer);
			TranStats stats_q2;
			std::vector<char> framebuffer_q2;
			q2_serializer.serialize(framebuffer_q2, stats_q2, image_transcoder_2, out_mesh_transcoder_2);
			framebuffer_q2.insert(framebuffer_q2.begin(), sizeof(long long), 0);
			
			TranStruct q3_serializer(deserializer);
			TranStats stats_q3;
			std::vector<char> framebuffer_q3;
			q3_serializer.serialize(framebuffer_q3, stats_q3, image_transcoder_3, out_mesh_transcoder_3);
			framebuffer_q3.insert(framebuffer_q3.begin(), sizeof(long long), 0);
			
			TranStruct q4_serializer(deserializer);
			TranStats stats_q4;
			std::vector<char> framebuffer_q4;
			q4_serializer.serialize(framebuffer_q4, stats_q4, image_transcoder_4, out_mesh_transcoder_4);
			framebuffer_q4.insert(framebuffer_q4.begin(), sizeof(long long), 0);
			
			TranStruct q5_serializer(deserializer);
			TranStats stats_q5;
			std::vector<char> framebuffer_q5;
			q5_serializer.serialize(framebuffer_q5, stats_q5, image_transcoder_5, out_mesh_transcoder_5);
			framebuffer_q5.insert(framebuffer_q5.begin(), sizeof(long long), 0);
			
			total_transcoding_time = timer.ElapsedUs() - total_transcoding_time;
			total_send_size = framebuffer_q1.size() + framebuffer_q2.size() + framebuffer_q3.size() + framebuffer_q4.size() + framebuffer_q5.size();
			
			// Transmit.

			producer_1.send(framebuffer_q1, framebuffer_q1.size());
			producer_2.send(framebuffer_q2, framebuffer_q2.size());
			producer_3.send(framebuffer_q3, framebuffer_q3.size());
			producer_4.send(framebuffer_q4, framebuffer_q4.size());
			producer_5.send(framebuffer_q5, framebuffer_q5.size());

			// Print info.
			#ifdef PRINT_STATS
				if (timer.ElapsedMs() >= GUI_UPDATE_MS)
				{
					timer.Restart();

					int64_t	total_image_encoding_time_1 = 0;
					int64_t total_image_decoding_time_1 = 0;
					int32_t	total_image_compressed_size_1 = 0;
					int32_t total_image_compressed_npix_1 = 0;
					int64_t	total_image_encoding_time_2 = 0;
					int64_t total_image_decoding_time_2 = 0;
					int32_t	total_image_compressed_size_2 = 0;
					int32_t total_image_compressed_npix_2 = 0;
					int64_t	total_image_encoding_time_3 = 0;
					int64_t total_image_decoding_time_3 = 0;
					int32_t	total_image_compressed_size_3 = 0;
					int32_t total_image_compressed_npix_3 = 0;
					int64_t	total_image_encoding_time_4 = 0;
					int64_t total_image_decoding_time_4 = 0;
					int32_t	total_image_compressed_size_4 = 0;
					int32_t total_image_compressed_npix_4 = 0;
					int64_t	total_image_encoding_time_5 = 0;
					int64_t total_image_decoding_time_5 = 0;
					int32_t	total_image_compressed_size_5 = 0;
					int32_t total_image_compressed_npix_5 = 0;
					const int gcc_sucks = deserializer.nImages;
					for (int i = 0; i < gcc_sucks; i++)
					{
						total_image_encoding_time_1 += stats_q1.image_encoding_time[i];
						total_image_decoding_time_1 += stats_q1.image_decoding_time[i];
						total_image_compressed_size_1 += stats_q1.image_compressed_size[i];
						total_image_compressed_npix_1 += stats_q1.image_compressed_npix[i];
						total_image_encoding_time_2 += stats_q2.image_encoding_time[i];
						total_image_decoding_time_2 += stats_q2.image_decoding_time[i];
						total_image_compressed_size_2 += stats_q2.image_compressed_size[i];
						total_image_compressed_npix_2 += stats_q2.image_compressed_npix[i];
						total_image_encoding_time_3 += stats_q3.image_encoding_time[i];
						total_image_decoding_time_3 += stats_q3.image_decoding_time[i];
						total_image_compressed_size_3 += stats_q3.image_compressed_size[i];
						total_image_compressed_npix_3 += stats_q3.image_compressed_npix[i];
						total_image_encoding_time_4 += stats_q4.image_encoding_time[i];
						total_image_decoding_time_4 += stats_q4.image_decoding_time[i];
						total_image_compressed_size_4 += stats_q4.image_compressed_size[i];
						total_image_compressed_npix_4 += stats_q4.image_compressed_npix[i];
						total_image_encoding_time_5 += stats_q5.image_encoding_time[i];
						total_image_decoding_time_5 += stats_q5.image_decoding_time[i];
						total_image_compressed_size_5 += stats_q5.image_compressed_size[i];
						total_image_compressed_npix_5 += stats_q5.image_compressed_npix[i];
					}

					std::cout
						<< "version                   : v" << VERSION << "\n"	
						<< "frame no                  : " << counter << "\n"
						<< "frames per second         : " << (counter - counter_at_last_gui_update) / (0.001 * GUI_UPDATE_MS) << "\n"

						<< "input data bytes          : " << data->size() << "\n"
						<< "input mesh codec          : " << EnumToStr::mesh_codec_type(in_mesh_transcoder->getType()) << "\n"

						<< "	(---quality 1---)" << "\n"
						<< "	output data bytes         : " << framebuffer_q1.size() << "\n"
						<< "	output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder_1->getQuality()) << "\n"
						<< "	output images quality     : " << EnumToStr::quality(image_transcoder_1->getQuality()) << "\n"
						<< "	output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder_1->getType()) << "\n"
						<< "	mesh size bytes           : " << stats_q1.mesh_compressed_size << "\n"
						<< "	mesh processing time ms   : " << (stats_q1.mesh_encoding_time + stats_q1.mesh_decoding_time) * 0.001 << "\n"
						<< "	mesh number of vertices   : " << q1_serializer.nV << "\n"
						<< "	mesh bits per vertex      : " << stats_q1.mesh_compressed_bpv << "\n"
						<< "	images processing unit    : " << EnumToStr::images_processing_unit(image_transcoder_1->getProcessingUnit()) << "\n"
						<< "	images compressed as      : " << EnumToStr::images_comp_type(image_transcoder_1->getType()) << "\n"
						<< "	images size bytes         : " << total_image_compressed_size_1 << "\n"
						<< "	images processing time ms : " << (total_image_encoding_time_1 + total_image_decoding_time_1) * 0.001 << "\n"
						<< "	number of images          : " << q1_serializer.nImages << "\n"
						<< "	images width pixels       : " << q1_serializer.images_w << "\n"
						<< "	images height pixels      : " << q1_serializer.images_h << "\n"
						<< "	images bits per pixel     : " << 8.0 * total_image_compressed_size_1 / total_image_compressed_npix_1 << "\n"
						<< "	(---quality 2---)" << "\n"
						<< "	output data bytes         : " << framebuffer_q2.size() + sizeof(int64_t) << "\n"
						<< "	output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder_2->getQuality()) << "\n"
						<< "	output images quality     : " << EnumToStr::quality(image_transcoder_2->getQuality()) << "\n"
						<< "	output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder_2->getType()) << "\n"
						<< "	mesh size bytes           : " << stats_q2.mesh_compressed_size << "\n"
						<< "	mesh processing time ms   : " << (stats_q2.mesh_encoding_time + stats_q2.mesh_decoding_time) * 0.001 << "\n"
						<< "	mesh number of vertices   : " << q2_serializer.nV << "\n"
						<< "	mesh bits per vertex      : " << stats_q2.mesh_compressed_bpv << "\n"
						<< "	images processing unit    : " << EnumToStr::images_processing_unit(image_transcoder_2->getProcessingUnit()) << "\n"
						<< "	images compressed as      : " << EnumToStr::images_comp_type(image_transcoder_2->getType()) << "\n"
						<< "	images size bytes         : " << total_image_compressed_size_2 << "\n"
						<< "	images processing time ms : " << (total_image_encoding_time_2 + total_image_decoding_time_2) * 0.001 << "\n"
						<< "	number of images          : " << q2_serializer.nImages << "\n"
						<< "	images width pixels       : " << q2_serializer.images_w << "\n"
						<< "	images height pixels      : " << q2_serializer.images_h << "\n"
						<< "	images bits per pixel     : " << 8.0 * total_image_compressed_size_2 / total_image_compressed_npix_2 << "\n"
						<< "	(---quality 3---)" << "\n"
						<< "	output data bytes         : " << framebuffer_q3.size() + sizeof(int64_t) << "\n"
						<< "	output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder_3->getQuality()) << "\n"
						<< "	output images quality     : " << EnumToStr::quality(image_transcoder_3->getQuality()) << "\n"
						<< "	output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder_3->getType()) << "\n"
						<< "	mesh size bytes           : " << stats_q3.mesh_compressed_size << "\n"
						<< "	mesh processing time ms   : " << (stats_q3.mesh_encoding_time + stats_q3.mesh_decoding_time) * 0.001 << "\n"
						<< "	mesh number of vertices   : " << q3_serializer.nV << "\n"
						<< "	mesh bits per vertex      : " << stats_q3.mesh_compressed_bpv << "\n"
						<< "	images processing unit    : " << EnumToStr::images_processing_unit(image_transcoder_3->getProcessingUnit()) << "\n"
						<< "	images compressed as      : " << EnumToStr::images_comp_type(image_transcoder_3->getType()) << "\n"
						<< "	images size bytes         : " << total_image_compressed_size_3 << "\n"
						<< "	images processing time ms : " << (total_image_encoding_time_3 + total_image_decoding_time_3) * 0.001 << "\n"
						<< "	number of images          : " << q3_serializer.nImages << "\n"
						<< "	images width pixels       : " << q3_serializer.images_w << "\n"
						<< "	images height pixels      : " << q3_serializer.images_h << "\n"
						<< "	images bits per pixel     : " << 8.0 * total_image_compressed_size_3 / total_image_compressed_npix_3 << "\n"
						<< "	(---quality 4---)" << "\n"
						<< "	output data bytes         : " << framebuffer_q4.size() + sizeof(int64_t) << "\n"
						<< "	output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder_4->getQuality()) << "\n"
						<< "	output images quality     : " << EnumToStr::quality(image_transcoder_4->getQuality()) << "\n"
						<< "	output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder_4->getType()) << "\n"
						<< "	mesh size bytes           : " << stats_q4.mesh_compressed_size << "\n"
						<< "	mesh processing time ms   : " << (stats_q4.mesh_encoding_time + stats_q4.mesh_decoding_time) * 0.001 << "\n"
						<< "	mesh number of vertices   : " << q4_serializer.nV << "\n"
						<< "	mesh bits per vertex      : " << stats_q4.mesh_compressed_bpv << "\n"
						<< "	images processing unit    : " << EnumToStr::images_processing_unit(image_transcoder_4->getProcessingUnit()) << "\n"
						<< "	images compressed as      : " << EnumToStr::images_comp_type(image_transcoder_4->getType()) << "\n"	
						<< "	images size bytes         : " << total_image_compressed_size_4 << "\n"
						<< "	images processing time ms : " << (total_image_encoding_time_4 + total_image_decoding_time_4) * 0.001 << "\n"
						<< "	number of images          : " << q4_serializer.nImages << "\n"
						<< "	images width pixels       : " << q4_serializer.images_w << "\n"
						<< "	images height pixels      : " << q4_serializer.images_h << "\n"
						<< "	images bits per pixel     : " << 8.0 * total_image_compressed_size_4 / total_image_compressed_npix_4 << "\n"
						<< "	(---quality 5---)" << "\n"
						<< "	output data bytes         : " << framebuffer_q5.size() + sizeof(int64_t) << "\n"
						<< "	output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder_5->getQuality()) << "\n"
						<< "	output images quality     : " << EnumToStr::quality(image_transcoder_5->getQuality()) << "\n"
						<< "	output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder_5->getType()) << "\n"
						<< "	mesh size bytes           : " << stats_q5.mesh_compressed_size << "\n"
						<< "	mesh processing time ms   : " << (stats_q5.mesh_encoding_time + stats_q5.mesh_decoding_time) * 0.001 << "\n"
						<< "	mesh number of vertices   : " << q5_serializer.nV << "\n"
						<< "	mesh bits per vertex      : " << stats_q5.mesh_compressed_bpv << "\n"
						<< "	images processing unit    : " << EnumToStr::images_processing_unit(image_transcoder_5->getProcessingUnit()) << "\n"
						<< "	images compressed as      : " << EnumToStr::images_comp_type(image_transcoder_5->getType()) << "\n"
						<< "	images size bytes         : " << total_image_compressed_size_5 << "\n"
						<< "	images processing time ms : " << (total_image_encoding_time_5 + total_image_decoding_time_5) * 0.001 << "\n"
						<< "	number of images          : " << q5_serializer.nImages << "\n"
						<< "	images width pixels       : " << q5_serializer.images_w << "\n"
						<< "	images height pixels      : " << q5_serializer.images_h << "\n"
						<< "	images bits per pixel     : " << 8.0 * total_image_compressed_size_5 / total_image_compressed_npix_5 << "\n"

						<< "total transcoding time ms : " << total_transcoding_time * 0.001 << "\n"
						<< "total send bytes          : " << total_send_size << "\n"	

						<< std::endl;

					counter_at_last_gui_update = counter;
				}
			#endif
	});

	netmod.start_async();

	while (true)
	{
		netmod.run();
	}

	return 0;
}