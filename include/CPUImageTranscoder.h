/**
	CPUImageTranscoder.h

	Image resizing, compression and decompression on CPU.

	@author Petros Drakoulis
*/

#pragma once

#include "ImageTranscoder.h"
#include "JPEGCompressor.h"
#include "Simd-master/src/Simd/SimdLib.h"
#include <cstring>

class CPUImageTranscoder final : public ImageTranscoder
{
	JPEGCompressor compressor;

public:
	CPUImageTranscoder()
	{
		this->setQuality(ImageTranscoder::quality::VERY_HIGH);
	}

	virtual ~CPUImageTranscoder() {}

	virtual void setQuality(
		ImageTranscoder::quality			quality
	);

	virtual void encode(
		std::vector<unsigned char>&				uncompressed_image,
		std::shared_ptr<npp::ImageNPP_8u_C3>&	unused,
		std::shared_ptr<npp::ImageNPP_8u_C4>&	unused_2,
		std::vector<unsigned char>&				compressed_image,
		unsigned int							image_w,
		unsigned int							image_h,
		TranStats&								stats,
		int										i_viewpoint
	);

	virtual void decode(
		std::vector<unsigned char>&				compressed_image,
		std::vector<unsigned char>&				uncompressed_image,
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
		return images_comp_type::JPEG;
	}

	virtual images_processing_unit getProcessingUnit()
	{
		return images_processing_unit::CPU_SIMD_ACCELERATED;
	}
};