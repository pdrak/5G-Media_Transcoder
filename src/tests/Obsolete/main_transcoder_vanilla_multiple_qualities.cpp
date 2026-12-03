/**
	main_transcoder.cpp

	A fully working transcoder.

	@author Petros Drakoulis
*/

#include <vector>
#include <fstream>
#include "CPUImageTranscoder.h"
#ifdef __linux__
#include "GPUImageTranscoder.h"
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

#define GUI_UPDATE_MS 1000
#define VERSION 2.4

int main(int argc, char* argv[])
{
	std::cout << "TRANSCODER ON !!! (v" << VERSION << ")\n" << std::endl;

	std::string broker_ip_port = argv[1];

	trans_net::trans_net_mod netmod;
	std::shared_ptr<MeshTranscoder> in_mesh_transcoder;

	networking_kafka_producer producer_1(broker_ip_port, "quality_1");
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder_1 = std::make_shared<DracoTranscoderExtra>();
	out_mesh_transcoder_1->setQuality(MeshTranscoder::quality::LOW);
	std::shared_ptr<ImageTranscoder> image_transcoder_1 = std::make_shared<GPUImageTranscoder>();
	image_transcoder_1->setQuality(ImageTranscoder::quality::LOW);
	networking_kafka_producer producer_2(broker_ip_port, "quality_2");
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder_2 = std::make_shared<DracoTranscoderExtra>();
	out_mesh_transcoder_2->setQuality(MeshTranscoder::quality::MID);
	std::shared_ptr<ImageTranscoder> image_transcoder_2 = std::make_shared<GPUImageTranscoder>();
	image_transcoder_2->setQuality(ImageTranscoder::quality::MID);
	networking_kafka_producer producer_3(broker_ip_port, "quality_3");
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder_3 = std::make_shared<DracoTranscoderExtra>();
	out_mesh_transcoder_3->setQuality(MeshTranscoder::quality::MID_HIGH);
	std::shared_ptr<ImageTranscoder> image_transcoder_3 = std::make_shared<GPUImageTranscoder>();
	image_transcoder_3->setQuality(ImageTranscoder::quality::MID_HIGH);
	networking_kafka_producer producer_4(broker_ip_port, "quality_4");
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder_4 = std::make_shared<DracoTranscoderExtra>();
	out_mesh_transcoder_4->setQuality(MeshTranscoder::quality::HIGH);
	std::shared_ptr<ImageTranscoder> image_transcoder_4 = std::make_shared<GPUImageTranscoder>();
	image_transcoder_4->setQuality(ImageTranscoder::quality::HIGH);
	networking_kafka_producer producer_5(broker_ip_port, "quality_5");
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder_5 = std::make_shared<DracoTranscoderExtra>();
	out_mesh_transcoder_5->setQuality(MeshTranscoder::quality::ULTRA);
	std::shared_ptr<ImageTranscoder> image_transcoder_5 = std::make_shared<GPUImageTranscoder>();
	image_transcoder_5->setQuality(ImageTranscoder::quality::ULTRA);

	StopWatch timer;
	uint64_t counter = 0;
	uint64_t counter_at_last_gui_update = 0;

	netmod.on_data_received().subscribe
	([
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
			uint64_t total_transcoding_time = timer.ElapsedUs();
			uint32_t total_send_size = 0;

			// Resolve message.

			std::vector<char> framebuffer_1(data->size() - sizeof(int64_t));
			memcpy(framebuffer_1.data(), data->data() + sizeof(int64_t), framebuffer_1.size());
			std::vector<char> framebuffer_2(data->size() - sizeof(int64_t));
			memcpy(framebuffer_2.data(), data->data() + sizeof(int64_t), framebuffer_2.size());
			std::vector<char> framebuffer_3(data->size() - sizeof(int64_t));
			memcpy(framebuffer_3.data(), data->data() + sizeof(int64_t), framebuffer_3.size());
			std::vector<char> framebuffer_4(data->size() - sizeof(int64_t));
			memcpy(framebuffer_4.data(), data->data() + sizeof(int64_t), framebuffer_4.size());
			std::vector<char> framebuffer_5(data->size() - sizeof(int64_t));
			memcpy(framebuffer_5.data(), data->data() + sizeof(int64_t), framebuffer_5.size());

			// Transcode.
			
			TranStruct transtruct_1;
			TranStats stats_1;
			transtruct_1.deserialize(framebuffer_1, image_transcoder_1, in_mesh_transcoder, stats_1);
			transtruct_1.serialize(framebuffer_1, image_transcoder_1, out_mesh_transcoder_1, stats_1);
			TranStruct transtruct_2;
			TranStats stats_2;
			transtruct_2.deserialize(framebuffer_2, image_transcoder_2, in_mesh_transcoder, stats_2);
			transtruct_2.serialize(framebuffer_2, image_transcoder_2, out_mesh_transcoder_2, stats_2);
			TranStruct transtruct_3;
			TranStats stats_3;
			transtruct_3.deserialize(framebuffer_3, image_transcoder_3, in_mesh_transcoder, stats_3);
			transtruct_3.serialize(framebuffer_3, image_transcoder_3, out_mesh_transcoder_3, stats_3);
			TranStruct transtruct_4;
			TranStats stats_4;
			transtruct_4.deserialize(framebuffer_4, image_transcoder_4, in_mesh_transcoder, stats_4);
			transtruct_4.serialize(framebuffer_4, image_transcoder_4, out_mesh_transcoder_4, stats_4);
			TranStruct transtruct_5;
			TranStats stats_5;
			transtruct_5.deserialize(framebuffer_5, image_transcoder_5, in_mesh_transcoder, stats_5);
			transtruct_5.serialize(framebuffer_5, image_transcoder_5, out_mesh_transcoder_5, stats_5);
			
			total_transcoding_time = timer.ElapsedUs() - total_transcoding_time;
			total_send_size = framebuffer_1.size() + framebuffer_2.size() + framebuffer_3.size() + framebuffer_4.size() + framebuffer_5.size();
			
			// Transmit.

			producer_1.send(framebuffer_1, framebuffer_1.size());
			producer_2.send(framebuffer_2, framebuffer_2.size());
			producer_3.send(framebuffer_3, framebuffer_3.size());
			producer_4.send(framebuffer_4, framebuffer_4.size());
			producer_5.send(framebuffer_5, framebuffer_5.size());

			// Print info.

			if (timer.ElapsedMs() >= GUI_UPDATE_MS)
			{
				timer.Restart();

				int64_t	total_image_encoding_time_1 = 0;
				int64_t total_image_decoding_time_1 = 0;
				int32_t	total_image_compressed_size_1 = 0;
				int32_t total_image_compressed_npix_1 = 0;
				const int gcc_sucks = transtruct_1.nImages;
				for (int i = 0; i < gcc_sucks; i++)
				{
					total_image_encoding_time_1 += stats_1.image_encoding_time[i];
					total_image_decoding_time_1 += stats_1.image_decoding_time[i];
					total_image_compressed_size_1 += stats_1.image_compressed_size[i];
					total_image_compressed_npix_1 += stats_1.image_compressed_npix[i];
				}
				int64_t	total_image_encoding_time_2 = 0;
				int64_t total_image_decoding_time_2 = 0;
				int32_t	total_image_compressed_size_2 = 0;
				int32_t total_image_compressed_npix_2 = 0;
				const int gcc_sucks_2 = transtruct_2.nImages;
				for (int i = 0; i < gcc_sucks_2; i++)
				{
					total_image_encoding_time_2 += stats_2.image_encoding_time[i];
					total_image_decoding_time_2 += stats_2.image_decoding_time[i];
					total_image_compressed_size_2 += stats_2.image_compressed_size[i];
					total_image_compressed_npix_2 += stats_2.image_compressed_npix[i];
				}
				int64_t	total_image_encoding_time_3 = 0;
				int64_t total_image_decoding_time_3 = 0;
				int32_t	total_image_compressed_size_3 = 0;
				int32_t total_image_compressed_npix_3= 0;
				const int gcc_sucks_3 = transtruct_3.nImages;
				for (int i = 0; i < gcc_sucks_3; i++)
				{
					total_image_encoding_time_3 += stats_3.image_encoding_time[i];
					total_image_decoding_time_3 += stats_3.image_decoding_time[i];
					total_image_compressed_size_3 += stats_3.image_compressed_size[i];
					total_image_compressed_npix_3 += stats_3.image_compressed_npix[i];
				}
				int64_t	total_image_encoding_time_4 = 0;
				int64_t total_image_decoding_time_4 = 0;
				int32_t	total_image_compressed_size_4 = 0;
				int32_t total_image_compressed_npix_4 = 0;
				const int gcc_sucks_4 = transtruct_4.nImages;
				for (int i = 0; i < gcc_sucks_4; i++)
				{
					total_image_encoding_time_4 += stats_4.image_encoding_time[i];
					total_image_decoding_time_4 += stats_4.image_decoding_time[i];
					total_image_compressed_size_4 += stats_4.image_compressed_size[i];
					total_image_compressed_npix_4 += stats_4.image_compressed_npix[i];
				}
				int64_t	total_image_encoding_time_5 = 0;
				int64_t total_image_decoding_time_5 = 0;
				int32_t	total_image_compressed_size_5 = 0;
				int32_t total_image_compressed_npix_5 = 0;
				const int gcc_sucks_5 = transtruct_5.nImages;
				for (int i = 0; i < gcc_sucks_5; i++)
				{
					total_image_encoding_time_5 += stats_5.image_encoding_time[i];
					total_image_decoding_time_5 += stats_5.image_decoding_time[i];
					total_image_compressed_size_5 += stats_5.image_compressed_size[i];
					total_image_compressed_npix_5 += stats_5.image_compressed_npix[i];
				}

				std::cout
					<< "version                   : v" << VERSION << "\n"	
					<< "frame no                  : " << counter << "\n"
					<< "frames per second         : " << (counter - counter_at_last_gui_update) / (0.001 * GUI_UPDATE_MS) << "\n"

					<< "input data bytes          : " << data->size() << "\n"
					<< "input mesh codec          : " << EnumToStr::mesh_codec_type(in_mesh_transcoder->getType()) << "\n"

					<< "	(---quality 1---)" << "\n"
					<< "	output data bytes         : " << framebuffer_1.size() + sizeof(int64_t) << "\n"
					<< "	output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder_1->getQuality()) << "\n"
					<< "	output images quality     : " << EnumToStr::quality(image_transcoder_1->getQuality()) << "\n"
					<< "	output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder_1->getType()) << "\n"
					<< "	mesh size bytes           : " << stats_1.mesh_compressed_size << "\n"
					<< "	mesh processing time ms   : " << (stats_1.mesh_encoding_time + stats_1.mesh_decoding_time) * 0.001 << "\n"
					<< "	mesh number of vertices   : " << transtruct_1.nV << "\n"
					<< "	mesh bits per vertex      : " << stats_1.mesh_compressed_bpv << "\n"
					<< "	images processing unit    : " << EnumToStr::images_processing_unit(image_transcoder_1->getProcessingUnit()) << "\n"
					<< "	images size bytes         : " << total_image_compressed_size_1 << "\n"
					<< "	images processing time ms : " << (total_image_encoding_time_1 + total_image_decoding_time_1) * 0.001 << "\n"
					<< "	number of images          : " << transtruct_1.nImages << "\n"
					<< "	images width pixels       : " << transtruct_1.images_w << "\n"
					<< "	images height pixels      : " << transtruct_1.images_h << "\n"
					<< "	images bits per pixel     : " << 8.0 * total_image_compressed_size_1 / total_image_compressed_npix_1 << "\n"
					<< "	(---quality 2---)" << "\n"
					<< "	output data bytes         : " << framebuffer_2.size() + sizeof(int64_t) << "\n"
					<< "	output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder_2->getQuality()) << "\n"
					<< "	output images quality     : " << EnumToStr::quality(image_transcoder_2->getQuality()) << "\n"
					<< "	output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder_2->getType()) << "\n"
					<< "	mesh size bytes           : " << stats_2.mesh_compressed_size << "\n"
					<< "	mesh processing time ms   : " << (stats_2.mesh_encoding_time + stats_2.mesh_decoding_time) * 0.001 << "\n"
					<< "	mesh number of vertices   : " << transtruct_2.nV << "\n"
					<< "	mesh bits per vertex      : " << stats_2.mesh_compressed_bpv << "\n"
					<< "	images processing unit    : " << EnumToStr::images_processing_unit(image_transcoder_2->getProcessingUnit()) << "\n"
					<< "	images size bytes         : " << total_image_compressed_size_2 << "\n"
					<< "	images processing time ms : " << (total_image_encoding_time_2 + total_image_decoding_time_2) * 0.001 << "\n"
					<< "	number of images          : " << transtruct_2.nImages << "\n"
					<< "	images width pixels       : " << transtruct_2.images_w << "\n"
					<< "	images height pixels      : " << transtruct_2.images_h << "\n"
					<< "	images bits per pixel     : " << 8.0 * total_image_compressed_size_2 / total_image_compressed_npix_2 << "\n"
					<< "	(---quality 3---)" << "\n"
					<< "	output data bytes         : " << framebuffer_3.size() + sizeof(int64_t) << "\n"
					<< "	output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder_3->getQuality()) << "\n"
					<< "	output images quality     : " << EnumToStr::quality(image_transcoder_3->getQuality()) << "\n"
					<< "	output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder_3->getType()) << "\n"
					<< "	mesh size bytes           : " << stats_3.mesh_compressed_size << "\n"
					<< "	mesh processing time ms   : " << (stats_3.mesh_encoding_time + stats_3.mesh_decoding_time) * 0.001 << "\n"
					<< "	mesh number of vertices   : " << transtruct_3.nV << "\n"
					<< "	mesh bits per vertex      : " << stats_3.mesh_compressed_bpv << "\n"
					<< "	images processing unit    : " << EnumToStr::images_processing_unit(image_transcoder_3->getProcessingUnit()) << "\n"
					<< "	images size bytes         : " << total_image_compressed_size_3 << "\n"
					<< "	images processing time ms : " << (total_image_encoding_time_3 + total_image_decoding_time_3) * 0.001 << "\n"
					<< "	number of images          : " << transtruct_3.nImages << "\n"
					<< "	images width pixels       : " << transtruct_3.images_w << "\n"
					<< "	images height pixels      : " << transtruct_3.images_h << "\n"
					<< "	images bits per pixel     : " << 8.0 * total_image_compressed_size_3 / total_image_compressed_npix_3 << "\n"
					<< "	(---quality 4---)" << "\n"
					<< "	output data bytes         : " << framebuffer_4.size() + sizeof(int64_t) << "\n"
					<< "	output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder_4->getQuality()) << "\n"
					<< "	output images quality     : " << EnumToStr::quality(image_transcoder_4->getQuality()) << "\n"
					<< "	output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder_4->getType()) << "\n"
					<< "	mesh size bytes           : " << stats_4.mesh_compressed_size << "\n"
					<< "	mesh processing time ms   : " << (stats_4.mesh_encoding_time + stats_4.mesh_decoding_time) * 0.001 << "\n"
					<< "	mesh number of vertices   : " << transtruct_4.nV << "\n"
					<< "	mesh bits per vertex      : " << stats_4.mesh_compressed_bpv << "\n"
					<< "	images processing unit    : " << EnumToStr::images_processing_unit(image_transcoder_4->getProcessingUnit()) << "\n"
					<< "	images size bytes         : " << total_image_compressed_size_4 << "\n"
					<< "	images processing time ms : " << (total_image_encoding_time_4 + total_image_decoding_time_4) * 0.001 << "\n"
					<< "	number of images          : " << transtruct_4.nImages << "\n"
					<< "	images width pixels       : " << transtruct_4.images_w << "\n"
					<< "	images height pixels      : " << transtruct_4.images_h << "\n"
					<< "	images bits per pixel     : " << 8.0 * total_image_compressed_size_4 / total_image_compressed_npix_4 << "\n"
					<< "	(---quality 5---)" << "\n"
					<< "	output data bytes         : " << framebuffer_5.size() + sizeof(int64_t) << "\n"
					<< "	output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder_5->getQuality()) << "\n"
					<< "	output images quality     : " << EnumToStr::quality(image_transcoder_5->getQuality()) << "\n"
					<< "	output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder_5->getType()) << "\n"
					<< "	mesh size bytes           : " << stats_5.mesh_compressed_size << "\n"
					<< "	mesh processing time ms   : " << (stats_5.mesh_encoding_time + stats_5.mesh_decoding_time) * 0.001 << "\n"
					<< "	mesh number of vertices   : " << transtruct_5.nV << "\n"
					<< "	mesh bits per vertex      : " << stats_5.mesh_compressed_bpv << "\n"
					<< "	images processing unit    : " << EnumToStr::images_processing_unit(image_transcoder_5->getProcessingUnit()) << "\n"
					<< "	images size bytes         : " << total_image_compressed_size_5 << "\n"
					<< "	images processing time ms : " << (total_image_encoding_time_5 + total_image_decoding_time_5) * 0.001 << "\n"
					<< "	number of images          : " << transtruct_5.nImages << "\n"
					<< "	images width pixels       : " << transtruct_5.images_w << "\n"
					<< "	images height pixels      : " << transtruct_5.images_h << "\n"
					<< "	images bits per pixel     : " << 8.0 * total_image_compressed_size_5 / total_image_compressed_npix_5 << "\n"
					
					<< "total transcoding time ms : " << total_transcoding_time * 0.001 << "\n"
					<< "total send bytes          : " << total_send_size << "\n"	
						
					<< std::endl;

				counter_at_last_gui_update = counter;
			}
		
	});

	netmod.start_async();

	while (true)
	{
		netmod.process();
	}

	return 0;
}