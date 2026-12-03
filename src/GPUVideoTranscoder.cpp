/**
	GPUVideoTranscoder.cpp

	Video encoding / decoding using GPU / CUDA.

	@author Petros Drakoulis
 
	Notes:	It is made to use images decoded with GPUImageTranscoder. If you want to use the CPUImageTranscoder instead, comment the appropriate cudaMemcpy, as found in encode.
*/

#include "GPUVideoTranscoder.h"
#include "ImageTools.h"
//#include <fstream>

//#define SAVE_DECOMPRESSED_IMAGES_TO_DEBUG
//#define SAVE_COMPRESSED_IMAGES_TO_DEBUG
//#define DEBUG_IMAGES_PATH "/home/drak/Desktop/Temps/testdata/lastframe_"

void GPUVideoTranscoder::setQuality(
	ImageTranscoder::quality			quality
) {
	switch (quality)
	{
	case ImageTranscoder::quality::VERY_LOW:
		this->bitrate = 1000000;
		this->quality_setting = ImageTranscoder::quality::VERY_LOW;
		break;
	case ImageTranscoder::quality::LOW:
		this->bitrate = 1250000;
		this->quality_setting = ImageTranscoder::quality::LOW;
		break;
	case ImageTranscoder::quality::MID:
		this->bitrate = 1500000;
		this->quality_setting = ImageTranscoder::quality::MID;
		break;
	case ImageTranscoder::quality::MID_HIGH:
		this->bitrate = 1750000;
		this->quality_setting = ImageTranscoder::quality::MID_HIGH;
		break;
	case ImageTranscoder::quality::HIGH:
		this->bitrate = 2000000;
		this->quality_setting = ImageTranscoder::quality::HIGH;
		break;
	case ImageTranscoder::quality::VERY_HIGH:
		this->bitrate = 2250000;
		this->quality_setting = ImageTranscoder::quality::VERY_HIGH;
		break;
	}
			
	if (this->encoder)
		NvPipe_Destroy(this->encoder);
	
	this->encoder = NvPipe_CreateEncoder(NVPIPE_BGRA32, CODEC, TYPE, this->bitrate, FRAMERATE);
	if (!this->encoder)
		std::cout << "NvPipe_CreateEncoder() failed! Error: " << NvPipe_GetError(NULL) << std::endl;
	
	this->force_I_frame = true;
	this->I_timer.Restart();
}

// Allways must be traversed from viewpoint 0 to 3.
// Encodes only 4-channel inputs
void GPUVideoTranscoder::encode(
	std::vector<unsigned char>&				uncompressed_image_cpu_alpha_channel,
	std::shared_ptr<npp::ImageNPP_8u_C3>&	unused,
	std::shared_ptr<npp::ImageNPP_8u_C4>&	uncompressed_image_gpu_alpha_channel,
	std::vector<unsigned char>&				compressed_image,
	unsigned int							image_w,
	unsigned int							image_h,
	TranStats&								stats,
	int										i_viewpoint
) {
	if(this->is_encoder)
	{
		this->timer.Restart();
		
		compressed_image.clear(); // It is shared between decoding and encoding.
		
		// Initialize collage.
		
		if(i_viewpoint == 0)
			this->collage = std::make_shared<npp::ImageNPP_8u_C4>(image_w, image_h * 4, false);

		// Create collage.
		
		// MY FIRST EVER -PURE- CUDA CALL !!! YEAH !!!!!!
		cudaMemcpy(this->collage->data(0, i_viewpoint * image_h), uncompressed_image_gpu_alpha_channel->data(0, 0), image_w * image_h * 4, cudaMemcpyDeviceToDevice); // Uses GPU jpeg decoder.
		//cudaMemcpy(this->collage->data(0, i_viewpoint * image_h), uncompressed_image_cpu_alpha_channel.data(), image_w * image_h * 4, cudaMemcpyHostToDevice); // Uses CPU jpeg decoder.
		
		// Finally compress collage.

		if(i_viewpoint == 3)
		{
			compressed_image.resize(4 * image_w * image_h * 4);
			
			if (this->I_timer.ElapsedMs() >= I_FRAME_INTERVAL_MS)
			{
				this->force_I_frame = true;
				this->I_timer.Restart();
			}
			
			uint64_t writtenbytes = NvPipe_Encode(this->encoder, this->collage->data(), this->collage->pitch(), compressed_image.data(), compressed_image.size(), image_w, image_h * 4, this->force_I_frame);

			this->force_I_frame = false;
			
			compressed_image.resize(writtenbytes);
		}
		
		// Update stats.

		stats.image_encoding_time[i_viewpoint] = this->timer.ElapsedUs();
		stats.image_compressed_size[i_viewpoint] = compressed_image.size();
		stats.image_compressed_npix[i_viewpoint] = image_w * image_h;
		stats.image_compressed_bpp[i_viewpoint] = 8.0 * stats.image_compressed_size[i_viewpoint] / stats.image_compressed_npix[i_viewpoint];
	
		#if defined(SAVE_COMPRESSED_IMAGES_TO_DEBUG)
		if(i_viewpoint == 3)
		{
			std::string testname = DEBUG_IMAGES_PATH "collage.GPUVIDEOencoded.bytes";
			std::ofstream fout(testname.c_str(), std::ios::out | std::ios::binary);
			fout.write((const char*)(compressed_image.data()), compressed_image.size());
			fout.close();
		}
		#endif
	}
}

// Allways must be traversed from viewpoint 0 to 3.
void GPUVideoTranscoder::decode(
	std::vector<unsigned char>&				compressed_image,
    std::vector<unsigned char>&				uncompressed_image_cpu,
	std::shared_ptr<npp::ImageNPP_8u_C3>&	unused,
	std::shared_ptr<npp::ImageNPP_8u_C4>&	unused_2,
    unsigned int							image_w,
    unsigned int							image_h,
    TranStats&								stats,
    int										i_viewpoint,
	bool									output_images_alpha_channel
) {
	if(this->is_decoder)
	{
		this->timer.Restart();

		// Collect output image pointers.
		
		this->uncompressed_image_cpu[i_viewpoint] = &uncompressed_image_cpu;
		
		// Finally decompress collage.
		
		std::vector<unsigned char> rgba_collage;
		std::vector<unsigned char> rgb_collage;
		
		if(i_viewpoint == 3)
		{
			rgba_collage.resize(4 * image_w * image_h * 4);
			uint64_t writtenbytes = NvPipe_Decode(this->decoder, compressed_image.data(), compressed_image.size(), rgba_collage.data(), image_w, image_h * 4);
			// On error, such as unable to decode P-frame due to missing I-frame, writtenbytes = 0.
		
			if(!output_images_alpha_channel)
				ImageTools::RGBAtoRGB(rgba_collage, rgb_collage); // +25ms
			
			// Seperate collage to distinct images.
			
			for (int i = 0; i < 4; i++)
			{
				if(output_images_alpha_channel)
				{
					this->uncompressed_image_cpu[i]->resize(4 * image_w * image_h);
					memcpy(this->uncompressed_image_cpu[i]->data(), &rgba_collage[i * 4 * image_w * image_h], 4 * image_w * image_h);
				}
				else
				{
					this->uncompressed_image_cpu[i]->resize(3 * image_w * image_h);
					memcpy(this->uncompressed_image_cpu[i]->data(), &rgb_collage[i * 3 * image_w * image_h], 3 * image_w * image_h);
				}
			}
		}

		// Update stats.

		stats.image_decoding_time[i_viewpoint] = this->timer.ElapsedUs();

		#if defined(SAVE_DECOMPRESSED_IMAGES_TO_DEBUG)
		if(i_viewpoint == 3)
		{
			if(output_images_alpha_channel)
			{ 
				ImageTools::saveRGBA(rgba_collage, image_w, image_h * 4, DEBUG_IMAGES_PATH "collage.GPUVIDEOdecoded.ppm");
		
				for (int i = 0; i < 4; i++)
				{
					std::string testname = DEBUG_IMAGES_PATH + std::to_string(i) + ".GPUVIDEOdecoded.ppm";
					ImageTools::saveRGBA(*(this->uncompressed_image_cpu[i]), image_w, image_h, testname);
				}
			}
			else
			{ 
				ImageTools::saveRGB(rgb_collage, image_w, image_h * 4, DEBUG_IMAGES_PATH "collage.GPUVIDEOdecoded.ppm");
		
				for (int i = 0; i < 4; i++)
				{
					std::string testname = DEBUG_IMAGES_PATH + std::to_string(i) + ".GPUVIDEOdecoded.ppm";
					ImageTools::saveRGB(*(this->uncompressed_image_cpu[i]), image_w, image_h, testname);
				}
			}	
		}
		#endif
	}
}