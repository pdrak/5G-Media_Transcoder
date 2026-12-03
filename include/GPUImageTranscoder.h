/**
	GPUImageTranscoder.h

	Image resizing, compression and decompression on GPU / CUDA.

	@author Petros Drakoulis
*/

#pragma once

#include "ImageTranscoder.h"
#include <cstring>
#include "NPPJpegCoder.h"
#include "ImageIO.h"
#include <memory>

#define eInterploationMode NPPI_INTER_LINEAR

class GPUImageTranscoder final : public ImageTranscoder
{
	int jpeg_quality;
	npp::NPPJpegCoder encoder;
	npp::NPPJpegCoder decoder;
	bool encoder_initialized = false;
	int encoder_old_image_w;
	int encoder_old_image_h;
	bool decoder_initialized = false;
	int decoder_old_image_w;
	int decoder_old_image_h;
	
public:
	GPUImageTranscoder()
	{
		this->setQuality(ImageTranscoder::quality::VERY_HIGH);
	}

	virtual ~GPUImageTranscoder()
	{
		if (this->encoder_initialized) this->encoder.release();
		if (this->decoder_initialized) this->decoder.release();
	}

	virtual void setQuality(
		ImageTranscoder::quality			quality
	);

	virtual void encode(
		std::vector<unsigned char>&				unused,
		std::shared_ptr<npp::ImageNPP_8u_C3>&	uncompressed_image_gpu,
		std::shared_ptr<npp::ImageNPP_8u_C4>&	unused_2,
		std::vector<unsigned char>&				compressed_image,
		unsigned int							image_w,
		unsigned int							image_h,
		TranStats&								stats,
		int										i_viewpoint
	);

	virtual void decode(
		std::vector<unsigned char>&				compressed_image,
		std::vector<unsigned char>&				unused,
		std::shared_ptr<npp::ImageNPP_8u_C3>&	uncompressed_image_gpu,
		std::shared_ptr<npp::ImageNPP_8u_C4>&	uncompressed_image_gpu_alpha_channel,
		unsigned int							image_w,
		unsigned int							image_h,
		TranStats&								stats,
		int										i_viewpoint,
		bool									output_images_alpha_channel
	);
	
	virtual images_comp_type getType()
	{
		return images_comp_type::JPEG;
	}
	
	virtual images_processing_unit getProcessingUnit()
	{
		return images_processing_unit::GPU_CUDA;
	}
};