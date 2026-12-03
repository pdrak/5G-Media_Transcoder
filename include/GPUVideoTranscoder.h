/**
	GPUVideoTranscoder.h

	Video encoding / decoding using GPU / CUDA.

	@author Petros Drakoulis
*/

#pragma once

#include "ImageTranscoder.h"
#include <NvPipe.h>
#include <vector>
#include <cstring>

#define CODEC NVPIPE_HEVC // or NVPIPE_H264
#define TYPE NVPIPE_LOSSY // or NVPIPE_LOSSLESS
#define FRAMERATE 11 // Reference fps where bitrate matches the desired.
#define I_FRAME_INTERVAL_MS 2500 // Send an I-frame at least every X ms.

class GPUVideoTranscoder final : public ImageTranscoder
{
	bool is_encoder = false;
	bool is_decoder = false;
	NvPipe* encoder = nullptr;
	NvPipe* decoder = nullptr;
	int bitrate;
	bool force_I_frame = false;
	std::shared_ptr<npp::ImageNPP_8u_C4> collage;
	std::vector<unsigned char>* uncompressed_image_cpu[4];
	StopWatch I_timer;
	
public:
	GPUVideoTranscoder(bool is_encoder, bool is_decoder)
	{
		if(is_encoder)
		{
			this->is_encoder = true;
			this->setQuality(ImageTranscoder::quality::VERY_HIGH); // setQuality() creates the encoder objects.
		}
		
		if(is_decoder)
		{
			this->is_decoder = true;
			
			this->decoder = NvPipe_CreateDecoder(NVPIPE_BGRA32, CODEC);
				if (!this->decoder)
					std::cout << "Failed to create decoder. Error: " << NvPipe_GetError(NULL) << std::endl;
		}
	}

	virtual ~GPUVideoTranscoder()
	{
		if(this->is_encoder) NvPipe_Destroy(this->encoder);
		
		if(this->is_decoder) NvPipe_Destroy(this->decoder);
	}
	
	virtual void setQuality(
		ImageTranscoder::quality			quality
	);

	virtual void encode(
		std::vector<unsigned char>&				uncompressed_image_cpu_alpha_channel,
		std::shared_ptr<npp::ImageNPP_8u_C3>&	unused,
		std::shared_ptr<npp::ImageNPP_8u_C4>&	uncompressed_image_gpu_alpha_channel,
		std::vector<unsigned char>&				compressed_image,
		unsigned int							image_w,
		unsigned int							image_h,
		TranStats&								stats,
		int										i_viewpoint
	);

	virtual void decode(
		std::vector<unsigned char>&				compressed_image,
		std::vector<unsigned char>&				uncompressed_image_cpu,
		std::shared_ptr<npp::ImageNPP_8u_C3>&	unused,
		std::shared_ptr<npp::ImageNPP_8u_C4>&	unused_2,
		unsigned int							image_w,
		unsigned int							image_h,
		TranStats&								stats,
		int										i_viewpoint,
		bool									output_images_alpha_channel 
	);
	
	virtual images_comp_type getType()
	{
		return images_comp_type::VIDEO;
	}
	
	virtual images_processing_unit getProcessingUnit()
	{
		return images_processing_unit::GPU_CUDA;
	}
};