/**
	GPUVideoDecoder.h

	Simplified header-only GPU video decoding.

	@author Petros Drakoulis

	Notes: Assumes that images are arranged in video one on top of another (video height = 4*image height , video width = image width).
*/

#pragma once

#include <NvPipe.h>
#include <vector>
#include <cstring> // memcpy
#include <iostream> // cout
#include "StopWatch.h"
#include "ImageTools.h"	// RGBAtoRGB

#define CODEC NVPIPE_HEVC // or NVPIPE_H264

class GPUVideoDecoder final
{
	NvPipe* decoder = nullptr;

public:
	GPUVideoDecoder()
	{
		this->decoder = NvPipe_CreateDecoder(NVPIPE_BGRA32, CODEC);
		if (!this->decoder)
			std::cout << "Failed to create decoder. Error: " << NvPipe_GetError(NULL) << std::endl;
	}

	~GPUVideoDecoder()
	{
		if (this->decoder)
			NvPipe_Destroy(this->decoder);
	}

	uint64_t decode( // Returns ms to decode.
		const std::vector<unsigned char>& compressed_video,
		std::vector<unsigned char>& uncompressed_image_0,
		std::vector<unsigned char>& uncompressed_image_1,
		std::vector<unsigned char>& uncompressed_image_2,
		std::vector<unsigned char>& uncompressed_image_3,
		const unsigned int image_w,
		const unsigned int image_h,
		const bool uncompressed_images_alpha_channel
	){
		StopWatch sw;

		// Decode video.
		std::vector<unsigned char> rgba_collage(4 * image_w * image_h * 4);
		uint64_t writtenbytes = NvPipe_Decode(this->decoder, compressed_video.data(), compressed_video.size(), rgba_collage.data(), image_w, image_h * 4);

		std::vector<unsigned char> rgb_collage;
		if (!uncompressed_images_alpha_channel)
			ImageTools::RGBAtoRGB(rgba_collage, rgb_collage); // +25ms

		// Seperate images.
		if (uncompressed_images_alpha_channel)
		{
			const int img_length = 4 * image_w * image_h;
			uncompressed_image_0.resize(img_length);
			uncompressed_image_1.resize(img_length);
			uncompressed_image_2.resize(img_length);
			uncompressed_image_3.resize(img_length);
			memcpy(uncompressed_image_0.data(), &rgba_collage[0], img_length);
			memcpy(uncompressed_image_1.data(), &rgba_collage[img_length], img_length);
			memcpy(uncompressed_image_2.data(), &rgba_collage[2 * img_length], img_length);
			memcpy(uncompressed_image_3.data(), &rgba_collage[3 * img_length], img_length);

			//ImageTools::saveRGBA(rgba_collage, image_w, image_h * 4, "C:/Users/vclab/Desktop/collage.ppm"); // Save collage in a file.
		}
		else
		{
			const int img_length = 3 * image_w * image_h;
			uncompressed_image_0.resize(img_length);
			uncompressed_image_1.resize(img_length);
			uncompressed_image_2.resize(img_length);
			uncompressed_image_3.resize(img_length);
			memcpy(uncompressed_image_0.data(), &rgb_collage[0], img_length);
			memcpy(uncompressed_image_1.data(), &rgb_collage[img_length], img_length);
			memcpy(uncompressed_image_2.data(), &rgb_collage[2 * img_length], img_length);
			memcpy(uncompressed_image_3.data(), &rgb_collage[3 * img_length], img_length);

			//ImageTools::saveRGB(rgb_collage, image_w, image_h * 4, "C:/Users/vclab/Desktop/collage.ppm"); // Save collage in a file.
		}

		return sw.ElapsedMs();
	}
};
