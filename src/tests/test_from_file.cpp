/**
	test_from_file.cpp

	A .pay file transcoding pipeline emulation.

	@author Petros Drakoulis
*/

#include <vector>
#include <fstream>
#include "CPUImageTranscoder.h"
#include "GPUImageTranscoder.h"
#include "GPUVideoTranscoder.h"
#include "CortoTranscoder.h"
#include "DracoTranscoder.h"
#include "OpenctmTranscoder.h"
#include "CortoTranscoderExtra.h"
#include "DracoTranscoderExtra.h"
#include "OpenctmTranscoderExtra.h"
#include "TranStruct.h"
#include "mesh_codec_type.h"
#include "EnumToStr.h"

#define EMULATE_RECEIVING_SIDE
//#define TWO_CONCURRENT_DECODINGS

int main(int argc, char* argv[])
{
	int out_mesh_codec = 1;	// 0 = CTM , 1 = DRACO , 2 = CORTO
	int img_proc_unit = 2;	// 0 = CPU , 1 = GPU , 2 = GPU_VIDEO
	
    int mesh_comp_qual = 4;
	int img_comp_qual = 4;
	int n_limit = 200;

	std::string inputpath = "/media/drak/Data/Drakoulis/Local/MyTemps/testdata/Kiki_960_540_Draco_Jpeg_50.pay";
	//std::string inputpath = "/testdata/_SpaceWars_Player1_Reconstruction_1.pay"; // For use in a docker.
	
	bool has_attributes = true;
	
	std::cout << inputpath << std::endl << std::endl;

	std::shared_ptr<MeshTranscoder> in_mesh_transcoder;
	std::shared_ptr<MeshTranscoder> out_mesh_transcoder;
	std::shared_ptr<ImageTranscoder> image_transcoder;
	std::shared_ptr<ImageTranscoder> video_image_transcoder;
	std::shared_ptr<ImageTranscoder> video_image_transcoder2;
#ifdef TWO_CONCURRENT_DECODINGS
	std::shared_ptr<ImageTranscoder> video_image_transcoder3;
#endif

	StopWatch timer;

	switch (img_proc_unit)
	{
	case 0:
		image_transcoder = std::make_shared<CPUImageTranscoder>();
		break;
	case 1:
		image_transcoder = std::make_shared<GPUImageTranscoder>();
		break;
	case 2:
		//image_transcoder = std::make_shared<CPUImageTranscoder>(); // Needs a change in GPUVideoTranscoder.cpp as well.
		image_transcoder = std::make_shared<GPUImageTranscoder>();
		video_image_transcoder = std::make_shared<GPUVideoTranscoder>(true, false);
		video_image_transcoder2 = std::make_shared<GPUVideoTranscoder>(false, true);
#ifdef TWO_CONCURRENT_DECODINGS
		video_image_transcoder3 = std::make_shared<GPUVideoTranscoder>(false, true);
#endif
	}
	switch (img_comp_qual)
	{
	case 1:
		(img_proc_unit==2?video_image_transcoder:image_transcoder)->setQuality(ImageTranscoder::quality::VERY_LOW);
		break;
	case 2:
		(img_proc_unit==2?video_image_transcoder:image_transcoder)->setQuality(ImageTranscoder::quality::LOW);
		break;
	case 3:
		(img_proc_unit==2?video_image_transcoder:image_transcoder)->setQuality(ImageTranscoder::quality::MID);
		break;
	case 4:
		(img_proc_unit==2?video_image_transcoder:image_transcoder)->setQuality(ImageTranscoder::quality::HIGH);
		break;
	case 5:
		(img_proc_unit==2?video_image_transcoder:image_transcoder)->setQuality(ImageTranscoder::quality::VERY_HIGH);
	}

	switch (out_mesh_codec)
	{
	case 0:
		out_mesh_transcoder = std::make_shared<OpenctmTranscoderExtra>();
		break;
	case 1:
		out_mesh_transcoder = std::make_shared<DracoTranscoderExtra>();
		break;
	case 2:
		out_mesh_transcoder = std::make_shared<CortoTranscoderExtra>();
	}
	switch (mesh_comp_qual)
	{
	case 1:
		out_mesh_transcoder->setQuality(MeshTranscoder::quality::VERY_LOW);
		break;
	case 2:
		out_mesh_transcoder->setQuality(MeshTranscoder::quality::LOW);
		break;
	case 3:
		out_mesh_transcoder->setQuality(MeshTranscoder::quality::MID);
		break;
	case 4:
		out_mesh_transcoder->setQuality(MeshTranscoder::quality::HIGH);
		break;
	case 5:
		out_mesh_transcoder->setQuality(MeshTranscoder::quality::VERY_HIGH);
	}

	std::ifstream inputstream(inputpath, std::ios::in | std::ios::binary);
	int32_t nFrames;
	inputstream.read((char*)(&nFrames), sizeof(nFrames));
	inputstream.seekg(sizeof(int32_t), std::ios::beg);
	nFrames = std::min(nFrames, n_limit);
	
	double avg_input_data_bytes = 0;
	double avg_output_data_bytes = 0;
	double avg_mesh_size_bytes = 0;
	double avg_mesh_processing_time_ms = 0;
	double avg_mesh_number_of_vertices = 0;
	double avg_mesh_bits_per_vertex = 0;
	double avg_images_size_bytes = 0;
	double avg_images_decoding_time_ms = 0;
	double avg_images_encoding_time_ms = 0;
	double avg_images_bits_per_pixel = 0;
	double avg_receiver_mesh_decoding_time_ms = 0;
	double avg_receiver_images_decoding_time_ms = 0;
	
	// MAIN LOOP
	for (int i = 1; i <= nFrames; i++)
	{
		int32_t framesize;
		inputstream.read((char*)(&framesize), sizeof(framesize));
		inputstream.seekg(sizeof(int64_t), std::ios::cur); // Stin arxi to frame exei 64bit timestamp to opoio prepei na parakampsoume
		std::vector<char> framebuffer(framesize - sizeof(int64_t));
		inputstream.read(framebuffer.data(), framebuffer.size());

		//if (i < 14) continue; // Go to specific frame.
		//if (i == 250) (img_proc_unit==2?video_image_transcoder:image_transcoder)->setQuality(ImageTranscoder::quality::MID); // Do sth at specific frame.
		//if (i == 10) getchar(); // Stop at specific frame.

		TranStats stats;
		TranStruct transtruct;
			
		// Decode.
		transtruct.deserialize(framebuffer, stats, image_transcoder, in_mesh_transcoder, img_proc_unit==2?true:false, true, true);
	
		// Encode.
		framebuffer.clear();
		transtruct.serialize(framebuffer, stats, img_proc_unit==2?video_image_transcoder:image_transcoder, out_mesh_transcoder, true, true);

		//////////// !!! LET BE TRANSMIT !!! ////////////
		
#ifdef EMULATE_RECEIVING_SIDE
		std::vector<char> framebuffer2(framebuffer);
		TranStats stats2;
		TranStruct transtruct2;
		std::shared_ptr<MeshTranscoder> in_mesh_transcoder2;
		transtruct2.deserialize(framebuffer2, stats2, img_proc_unit==2?video_image_transcoder2:image_transcoder, in_mesh_transcoder2, img_proc_unit==2?true:false, true, true);
	#ifdef TWO_CONCURRENT_DECODINGS
		std::vector<char> framebuffer3(framebuffer);
		TranStats stats3;
		TranStruct transtruct3;
		std::shared_ptr<MeshTranscoder> in_mesh_transcoder3;
		transtruct3.deserialize(framebuffer3, stats3, img_proc_unit==2?video_image_transcoder3:image_transcoder, in_mesh_transcoder3, img_proc_unit==2?true:false, true, true);
	#endif	
#endif

		// Print stats.
		int64_t	total_image_encoding_time = 0;
		int64_t total_image_decoding_time = 0;
		int32_t	total_image_compressed_size = 0;
		int32_t total_image_compressed_npix = 0;
		
		for (int j = 0; j < transtruct2.nImages; j++)
		{
			total_image_encoding_time += stats.image_encoding_time[j];
			total_image_decoding_time += stats.image_decoding_time[j];
			total_image_compressed_size += stats.image_compressed_size[j];
			total_image_compressed_npix += stats.image_compressed_npix[j];
		}

		std::cout
			<< "frame #                   : " << i << "\n"
			<< "----TRANSCODER----\n"

			<< "input data bytes          : " << framesize << "\n"
			<< "input mesh codec          : " << EnumToStr::mesh_codec_type(in_mesh_transcoder->getType()) << "\n"

			<< "output data bytes         : " << framebuffer.size() + sizeof(int64_t) << "\n"
			<< "output mesh quality       : " << EnumToStr::quality(out_mesh_transcoder->getQuality()) << "\n"
			<< "output images quality     : " << EnumToStr::quality((img_proc_unit==2?video_image_transcoder:image_transcoder)->getQuality()) << "\n"

			<< "output mesh codec         : " << EnumToStr::mesh_codec_type(out_mesh_transcoder->getType()) << "\n"
			<< "mesh size bytes           : " << stats.mesh_compressed_size << "\n"
			<< "mesh processing time ms   : " << (stats.mesh_encoding_time + stats.mesh_decoding_time) * 0.001 << "\n"
			<< "mesh number of vertices   : " << transtruct2.nV << "\n"
			<< "mesh bits per vertex      : " << stats.mesh_compressed_bpv << "\n"

			<< "images processing unit    : " << EnumToStr::images_processing_unit((img_proc_unit==2?video_image_transcoder:image_transcoder)->getProcessingUnit()) << "\n"
			<< "images compressed as      : " << EnumToStr::images_comp_type((img_proc_unit==2?video_image_transcoder:image_transcoder)->getType()) << "\n"
			<< "images size bytes         : " << total_image_compressed_size << "\n"
			<< "images decoding time ms   : " << stats.image_decoding_time[0] * 0.001 + stats.image_decoding_time[1] * 0.001 + stats.image_decoding_time[2] * 0.001 + stats.image_decoding_time[3] * 0.001 << "\n"
			<< "images encoding time ms   : " << stats.image_encoding_time[0] * 0.001 + stats.image_encoding_time[1] * 0.001 + stats.image_encoding_time[2] * 0.001 + stats.image_encoding_time[3] * 0.001 << "\n" 
			<< "number of images          : " << transtruct2.nImages << "\n"
			<< "images width pixels       : " << transtruct2.images_w << "\n"
			<< "images height pixels      : " << transtruct2.images_h << "\n"
			<< "images bits per pixel     : " << 8.0 * total_image_compressed_size / total_image_compressed_npix << "\n"

			#ifdef EMULATE_RECEIVING_SIDE
			<< "----RECEIVER-----" << "\n"
			<< "mesh decoding time ms     : " << stats2.mesh_decoding_time * 0.001 << "\n"
			<< "images decoding time ms   : " << stats2.image_decoding_time[0] * 0.001 + stats2.image_decoding_time[1] * 0.001 + stats2.image_decoding_time[2] * 0.001 + stats2.image_decoding_time[3] * 0.001 << "\n"
			#endif
				
			<< std::endl;
		
		avg_input_data_bytes += (1.0 * framesize) / nFrames;
		avg_output_data_bytes += (1.0 * framebuffer.size() + sizeof(int64_t)) / nFrames;
		avg_mesh_size_bytes += (1.0 * stats.mesh_compressed_size) / nFrames;
		avg_mesh_processing_time_ms += (1.0 * (stats.mesh_encoding_time + stats.mesh_decoding_time) * 0.001) / nFrames;
		avg_mesh_number_of_vertices += (1.0 * transtruct2.nV) / nFrames;
		avg_mesh_bits_per_vertex += (1.0 * stats.mesh_compressed_bpv) / nFrames;
		avg_images_size_bytes += (1.0 * total_image_compressed_size) / nFrames;
		avg_images_decoding_time_ms += (1.0 * stats.image_decoding_time[0] * 0.001 + stats.image_decoding_time[1] * 0.001 + stats.image_decoding_time[2] * 0.001 + stats.image_decoding_time[3] * 0.001) / nFrames;
		avg_images_encoding_time_ms += (1.0 * stats.image_encoding_time[0] * 0.001 + stats.image_encoding_time[1] * 0.001 + stats.image_encoding_time[2] * 0.001 + stats.image_encoding_time[3] * 0.001) / nFrames;
		avg_images_bits_per_pixel += (1.0 * 8.0 * total_image_compressed_size / total_image_compressed_npix) / nFrames;
#ifdef EMULATE_RECEIVING_SIDE
		avg_receiver_mesh_decoding_time_ms += (1.0 * stats2.mesh_decoding_time * 0.001) / nFrames;
		avg_receiver_images_decoding_time_ms += (1.0 * stats2.image_decoding_time[0] * 0.001 + stats2.image_decoding_time[1] * 0.001 + stats2.image_decoding_time[2] * 0.001 + stats2.image_decoding_time[3] * 0.001) / nFrames;
#endif
	}
	
	inputstream.close();
	
	std::cout
		<< "######## Average of " << nFrames << " frames ########\n"
		<< "----TRANSCODER----\n"
		<< "input data bytes          : " << avg_input_data_bytes << "\n"
		<< "output data bytes         : " << avg_output_data_bytes << "\n"
		<< "mesh size bytes           : " << avg_mesh_size_bytes << "\n"
		<< "mesh processing time ms   : " << avg_mesh_processing_time_ms << "\n"
		<< "mesh number of vertices   : " << avg_mesh_number_of_vertices << "\n"
		<< "mesh bits per vertex      : " << avg_mesh_bits_per_vertex << "\n"
		<< "images size bytes         : " << avg_images_size_bytes << "\n"
		<< "images decoding time ms   : " << avg_images_decoding_time_ms << "\n"
		<< "images encoding time ms   : " << avg_images_encoding_time_ms << "\n"
		<< "images bits per pixel     : " << avg_images_bits_per_pixel << "\n"
#ifdef EMULATE_RECEIVING_SIDE
		<< "----RECEIVER-----" << "\n"
		<< "mesh decoding time ms     : " << avg_receiver_mesh_decoding_time_ms << "\n"
		<< "images decoding time ms   : " << avg_receiver_images_decoding_time_ms << "\n"
#endif
		<< std::endl;
	
	return 0;
}