/**
	ImageTranscoder.h

	All kinds of image transcoders must obey this interface.

	@author Petros Drakoulis
*/

#pragma once

#include <vector>
#include <memory>
#include "CameraParams.h"
#include "StopWatch.h"
#include "TranStats.h"
#include "images_comp_type.h"
#include "images_processing_unit.h"
#include "ImageIO.h"
#include "ImageTools.h"

class ImageTranscoder
{
public:
	enum class quality : int
	{
		VERY_LOW,
		LOW,
		MID,
		MID_HIGH,
		HIGH,
		VERY_HIGH
	};

protected:
	StopWatch timer;
	ImageTranscoder::quality quality_setting;

public:
    float downscaling_factor = 1.0; // no-resize

	virtual void setQuality(
		ImageTranscoder::quality			quality
	) = 0;

	ImageTranscoder::quality getQuality()
	{
		return quality_setting;
	}

	virtual void encode(
		std::vector<unsigned char>&				uncompressed_image,
		std::shared_ptr<npp::ImageNPP_8u_C3>&	uncompressed_image_gpu,
		std::shared_ptr<npp::ImageNPP_8u_C4>&	uncompressed_image_gpu_alpha_channel,
		std::vector<unsigned char>&				compressed_image,
		unsigned int							image_w,
		unsigned int							image_h,
		TranStats&								stats,
		int										i_viewpoint
	) = 0;

	virtual void decode(
		std::vector<unsigned char>&				compressed_image,
		std::vector<unsigned char>&				uncompressed_image,
		std::shared_ptr<npp::ImageNPP_8u_C3>&	uncompressed_image_gpu,
		std::shared_ptr<npp::ImageNPP_8u_C4>&	uncompressed_image_gpu_alpha_channel,
		unsigned int							image_w,
		unsigned int							image_h,
		TranStats&								stats,
		int										i_viewpoint,
		bool									output_images_alpha_channel
	) = 0;

	virtual images_comp_type getType() = 0;

	virtual images_processing_unit getProcessingUnit() = 0;

	virtual ~ImageTranscoder() {} // Evil memory leak without it!
};