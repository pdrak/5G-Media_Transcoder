/**
	GPUImageTranscoder.cpp

	Image resizing, compression and decompression on GPU / CUDA.

	@author Petros Drakoulis
*/

#include "GPUImageTranscoder.h"
//#include <fstream>

//#define SAVE_COMPRESSED_IMAGES_TO_DEBUG
//#define DEBUG_IMAGES_PATH "/media/drak/Data/Drakoulis/Local/MyTemps/testdata/lastframe_"

void GPUImageTranscoder::setQuality(
	ImageTranscoder::quality			quality
) {
	switch (quality)
	{
	case ImageTranscoder::quality::VERY_LOW:
		this->quality_setting = ImageTranscoder::quality::VERY_LOW;
		this->jpeg_quality = 30;
		this->downscaling_factor = 0.5;
		break;
	case ImageTranscoder::quality::LOW:
		this->quality_setting = ImageTranscoder::quality::LOW;
		this->jpeg_quality = 30;
		this->downscaling_factor = 0.6;
		break;
	case ImageTranscoder::quality::MID:
		this->quality_setting = ImageTranscoder::quality::MID;
		this->jpeg_quality = 30;
		this->downscaling_factor = 0.7;
		break;
	case ImageTranscoder::quality::MID_HIGH:
		this->quality_setting = ImageTranscoder::quality::MID_HIGH;
		this->jpeg_quality = 30;
		this->downscaling_factor = 0.8;
		break;
	case ImageTranscoder::quality::HIGH:
		this->quality_setting = ImageTranscoder::quality::HIGH;
		this->jpeg_quality = 30;
		this->downscaling_factor = 0.9;
		break;
	case ImageTranscoder::quality::VERY_HIGH:
		this->quality_setting = ImageTranscoder::quality::VERY_HIGH;
		this->jpeg_quality = 30;
		this->downscaling_factor = 1.0;
		break;
	}
}

// Encodes only 3-channel inputs
void GPUImageTranscoder::encode(
	std::vector<unsigned char>&				unused,
	std::shared_ptr<npp::ImageNPP_8u_C3>&	uncompressed_image_gpu,
	std::shared_ptr<npp::ImageNPP_8u_C4>&	unused_2,
	std::vector<unsigned char>&				compressed_image,
	unsigned int							image_w,
	unsigned int							image_h,
	TranStats&								stats,
	int										i_viewpoint
) {
	this->timer.Restart();

    unsigned char* image_data_ptr = uncompressed_image_gpu->data();
    std::shared_ptr<npp::ImageNPP_8u_C3> resized;

    // Resize.

	if (this->downscaling_factor != 1.0)
	{
	    resized = std::make_shared<npp::ImageNPP_8u_C3>(image_w * this->downscaling_factor, image_h * this->downscaling_factor, false);
	    NppiSize srcSize = {image_w, image_h};
        NppiRect srcROI = {0, 0, image_w, image_h};
        NppiRect dstROI;
        nppiGetResizeRect(srcROI, &dstROI, this->downscaling_factor, this->downscaling_factor, 0.5, 0.5, eInterploationMode);

	    NppStatus e = nppiResizeSqrPixel_8u_C3R(uncompressed_image_gpu->data(), srcSize, uncompressed_image_gpu->pitch(), srcROI, resized->data(), resized->pitch(), dstROI, this->downscaling_factor, this->downscaling_factor, 0.5, 0.5, eInterploationMode);
		
        image_data_ptr = resized->data();
		image_w *= this->downscaling_factor;
		image_h *= this->downscaling_factor;
	}

	// Compress.

	size_t maxlength = image_w * image_h * 3 + 256;
	size_t writtenbytes;
    compressed_image.resize(maxlength);

	if (!this->encoder_initialized)
	{
		this->encoder_initialized = true;
		this->encoder.init(image_w, image_h, this->jpeg_quality);
		this->encoder_old_image_w = image_w;
		this->encoder_old_image_h = image_h;
	}
	else if(image_w != this->encoder_old_image_w || image_h != this->encoder_old_image_h)
	{
		this->encoder.release();
		this->encoder.init(image_w, image_h, this->jpeg_quality);
		this->encoder_old_image_w = image_w;
		this->encoder_old_image_h = image_h;
	}

    this->encoder.encode(image_data_ptr, compressed_image.data(), &writtenbytes, maxlength);
	
	compressed_image.resize(writtenbytes);

	// Update stats.

	stats.image_encoding_time[i_viewpoint] = this->timer.ElapsedUs();
	stats.image_compressed_size[i_viewpoint] = compressed_image.size();
	stats.image_compressed_npix[i_viewpoint] = image_w * image_h;
	stats.image_compressed_bpp[i_viewpoint] = 8.0 * stats.image_compressed_size[i_viewpoint] / stats.image_compressed_npix[i_viewpoint];

	#if defined(SAVE_COMPRESSED_IMAGES_TO_DEBUG)
	std::string testname = DEBUG_IMAGES_PATH + std::to_string(i_viewpoint) + ".GPUencoded.jpg";
    std::ofstream fout(testname.c_str(), std::ios::out | std::ios::binary);
    fout.write((const char*)(compressed_image.data()), compressed_image.size());
    fout.close();
	#endif
}

void GPUImageTranscoder::decode(
	std::vector<unsigned char>&				compressed_image,
    std::vector<unsigned char>&				unused,
	std::shared_ptr<npp::ImageNPP_8u_C3>&	uncompressed_image_gpu,
	std::shared_ptr<npp::ImageNPP_8u_C4>&	uncompressed_image_gpu_alpha_channel,
    unsigned int							image_w,
    unsigned int							image_h,
    TranStats&								stats,
    int										i_viewpoint,
	bool									output_images_alpha_channel
) {
	this->timer.Restart();

    if(output_images_alpha_channel)
		uncompressed_image_gpu_alpha_channel = std::make_shared<npp::ImageNPP_8u_C4>(image_w, image_h, false);
	else
		uncompressed_image_gpu = std::make_shared<npp::ImageNPP_8u_C3>(image_w, image_h, false);
		
	if (!this->decoder_initialized)
	{
		this->decoder_initialized = true;
		this->decoder.init(image_w, image_h, 100);
		this->decoder_old_image_w = image_w;
		this->decoder_old_image_h = image_h;
	}
	else if(image_w != this->decoder_old_image_w || image_h != this->decoder_old_image_h)
	{
		this->decoder.release();
		this->decoder.init(image_w, image_h, 100);
		this->decoder_old_image_w = image_w;
		this->decoder_old_image_h = image_h;
	}
	
	if(output_images_alpha_channel)
		this->decoder.decode(compressed_image.data(), compressed_image.size(), uncompressed_image_gpu_alpha_channel->data(), uncompressed_image_gpu_alpha_channel->pitch(), 2);
	else
		this->decoder.decode(compressed_image.data(), compressed_image.size(), uncompressed_image_gpu->data(), uncompressed_image_gpu->pitch(), 1);
	
	// Update stats.

	stats.image_decoding_time[i_viewpoint] = this->timer.ElapsedUs();
}