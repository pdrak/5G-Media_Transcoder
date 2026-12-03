/**
	CPUImageTranscoder.cpp

	Image resizing, compression and decompression on CPU.

	@author Petros Drakoulis
*/

#include "CPUImageTranscoder.h"
//#include <fstream>

//#define SAVE_DECOMPRESSED_IMAGES_TO_DEBUG
//#define SAVE_COMPRESSED_IMAGES_TO_DEBUG
//#define DEBUG_IMAGES_PATH "/media/drak/Data/Drakoulis/Local/MyTemps/testdata/lastframe_"

void CPUImageTranscoder::setQuality(
	ImageTranscoder::quality			quality
) {
	switch (quality)
	{
	case ImageTranscoder::quality::VERY_LOW:
		this->quality_setting = ImageTranscoder::quality::VERY_LOW;
		this->compressor.setCompressionQuality(30);
		this->downscaling_factor = 0.5;
		break;
	case ImageTranscoder::quality::LOW:
		this->quality_setting = ImageTranscoder::quality::LOW;
		this->compressor.setCompressionQuality(30);
		this->downscaling_factor = 0.6;
		break;
	case ImageTranscoder::quality::MID:
		this->quality_setting = ImageTranscoder::quality::MID;
		this->compressor.setCompressionQuality(30);
		this->downscaling_factor = 0.7;
		break;
	case ImageTranscoder::quality::MID_HIGH:
		this->quality_setting = ImageTranscoder::quality::MID_HIGH;
		this->compressor.setCompressionQuality(30);
		this->downscaling_factor = 0.8;
		break;
	case ImageTranscoder::quality::HIGH:
		this->quality_setting = ImageTranscoder::quality::HIGH;
		this->compressor.setCompressionQuality(30);
		this->downscaling_factor = 0.9;
		break;
	case ImageTranscoder::quality::VERY_HIGH:
		this->quality_setting = ImageTranscoder::quality::VERY_HIGH;
		this->compressor.setCompressionQuality(30);
		this->downscaling_factor = 1.0;
		break;
	}
}

// Encodes only 3-channel inputs
void CPUImageTranscoder::encode( 
	std::vector<unsigned char>&				uncompressed_image,
	std::shared_ptr<npp::ImageNPP_8u_C3>&	unused,
	std::shared_ptr<npp::ImageNPP_8u_C4>&	unused_2,
	std::vector<unsigned char>&				compressed_image,
	unsigned int							image_w,
	unsigned int							image_h,
	TranStats&								stats,
	int										i_viewpoint
) {
	this->timer.Restart();

	// Resize.

	if (this->downscaling_factor != 1.0)
	{
		std::vector<unsigned char> resized_image( (image_w * this->downscaling_factor) * (image_h * this->downscaling_factor) * 3);
		SimdResizeBilinear(uncompressed_image.data(), image_w, image_h, image_w * 3, resized_image.data(), image_w * this->downscaling_factor, image_h * this->downscaling_factor, (image_w * this->downscaling_factor) * 3, 3);
		uncompressed_image = std::move(resized_image);
		image_w *= this->downscaling_factor;
		image_h *= this->downscaling_factor;
	}

	// Compress.

	BufferRef<unsigned char> buffer_ref = this->compressor.compressImage(uncompressed_image.data(), image_w, image_h);

	// Copy internal buffer to external vector.

	compressed_image.resize(buffer_ref.getSize());
	memcpy(compressed_image.data(), buffer_ref.getBuffer(), buffer_ref.getSize());

	// Update stats.

	stats.image_encoding_time[i_viewpoint] = this->timer.ElapsedUs();
	stats.image_compressed_size[i_viewpoint] = buffer_ref.getSize();
	stats.image_compressed_npix[i_viewpoint] = image_w * image_h;
	stats.image_compressed_bpp[i_viewpoint] = 8.0 * stats.image_compressed_size[i_viewpoint] / stats.image_compressed_npix[i_viewpoint];

	#if defined(SAVE_COMPRESSED_IMAGES_TO_DEBUG)
	std::string testname = DEBUG_IMAGES_PATH + std::to_string(i_viewpoint) + ".CPUencoded.jpg";
    std::ofstream fout(testname.c_str(), std::ios::out | std::ios::binary);
    fout.write((const char*)(compressed_image.data()), compressed_image.size());
    fout.close();
	#endif
}

void CPUImageTranscoder::decode(
	std::vector<unsigned char>&				compressed_image,
	std::vector<unsigned char>&				uncompressed_image,
	std::shared_ptr<npp::ImageNPP_8u_C3>&	unused,
	std::shared_ptr<npp::ImageNPP_8u_C4>&	unused_2,
	unsigned int							image_w,
	unsigned int							image_h,
	TranStats&								stats,
	int										i_viewpoint,
	bool									output_images_alpha_channel
) {
	this->timer.Restart();

	Image* UncompressedImagePtr;
			
	if (output_images_alpha_channel)
		UncompressedImagePtr = &this->compressor.decompressImageAlphaChannel(compressed_image.data(), compressed_image.size());
	else
		UncompressedImagePtr = &this->compressor.decompressImage(compressed_image.data(), compressed_image.size());

	// Copy internal buffer to external vector.

	uncompressed_image.resize(UncompressedImagePtr->data.getSizeInBytes());
	memcpy(uncompressed_image.data(), UncompressedImagePtr->data.getBuffer(), uncompressed_image.size());

	// Update stats.

	stats.image_decoding_time[i_viewpoint] = this->timer.ElapsedUs();
	
	#if defined(SAVE_DECOMPRESSED_IMAGES_TO_DEBUG)
	std::string testname = DEBUG_IMAGES_PATH + std::to_string(i_viewpoint) + ".CPUdecoded.ppm";
	if(output_images_alpha_channel)
		ImageTools::saveRGBA(uncompressed_image, image_w, image_h, testname);
	else
		ImageTools::saveRGB(uncompressed_image, image_w, image_h, testname);
	#endif
}