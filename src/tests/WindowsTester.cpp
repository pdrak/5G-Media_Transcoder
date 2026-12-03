/**
	WindowsTester.cpp

	Testing app to check if concurrent video decoding works.

	@author Petros Drakoulis
*/

#include <vector>
#include <fstream>
#include <string>
//#include "GPUVideoTranscoder.h"
#include "GPUVideoDecoder.h" 
#include "ImageTools.h"

#define FOLDER_A_PATH "C:\\Users\\vclab\\Desktop\\A\\"
#define FOLDER_B_PATH "C:\\Users\\vclab\\Desktop\\B\\"
#define BYTE_FILES_NAME "\\lastframe_collage.GPUVIDEOencoded.bytes"
#define BYTE_FILES_FROM_0_TO 9
#define A_VIDEO_W 960
#define A_VIDEO_H 540
#define B_VIDEO_W 1920
#define B_VIDEO_H 1080
#define ALPHA_CHANNEL false

// Using GPUVideoDecoder class.
int main(int argc, char* argv[])
{
	GPUVideoDecoder A_decoder;
	GPUVideoDecoder B_decoder;

	for (int i = 0; i <= BYTE_FILES_FROM_0_TO; i++)
	{
		std::ifstream A_stream(FOLDER_A_PATH + std::to_string(i) + BYTE_FILES_NAME, std::ios::in | std::ios::binary);
		std::ifstream B_stream(FOLDER_B_PATH + std::to_string(i) + BYTE_FILES_NAME, std::ios::in | std::ios::binary);
		std::vector<unsigned char> A_comp;
		std::vector<unsigned char> B_comp;
		std::vector<unsigned char> A_unc[4];
		std::vector<unsigned char> B_unc[4];

		if (A_stream.good())
		{
			A_stream.seekg(0, std::ios::end);
			std::streampos length(A_stream.tellg());
			A_stream.seekg(0, std::ios::beg);
			A_comp.resize(static_cast<std::size_t>(length));
			A_stream.read((char*)(A_comp.data()), static_cast<std::size_t>(length));

			std::cout << A_decoder.decode(A_comp, A_unc[0], A_unc[1], A_unc[2], A_unc[3], A_VIDEO_W, A_VIDEO_H, ALPHA_CHANNEL) << std::endl;

			for (int j = 0; j < 4; j++)
			{
				std::string testname = FOLDER_A_PATH + std::to_string(i) + "\\" + std::to_string(j) + "_GPUVIDEOdecoded.ppm";
				if (ALPHA_CHANNEL)
					ImageTools::saveRGBA(A_unc[j], A_VIDEO_W, A_VIDEO_H, testname);
				else
					ImageTools::saveRGB(A_unc[j], A_VIDEO_W, A_VIDEO_H, testname);
			}
		}

		if (B_stream.good())
		{
			B_stream.seekg(0, std::ios::end);
			std::streampos length(B_stream.tellg());
			B_stream.seekg(0, std::ios::beg);
			B_comp.resize(static_cast<std::size_t>(length));
			B_stream.read((char*)(B_comp.data()), static_cast<std::size_t>(length));

			std::cout << B_decoder.decode(B_comp, B_unc[0], B_unc[1], B_unc[2], B_unc[3], B_VIDEO_W, B_VIDEO_H, ALPHA_CHANNEL) << std::endl;

			for (int j = 0; j < 4; j++)
			{
				std::string testname = FOLDER_B_PATH + std::to_string(i) + "\\" + std::to_string(j) + "_GPUVIDEOdecoded.ppm";
				if (ALPHA_CHANNEL)
					ImageTools::saveRGBA(B_unc[j], B_VIDEO_W, B_VIDEO_H, testname);
				else
					ImageTools::saveRGB(B_unc[j], B_VIDEO_W, B_VIDEO_H, testname);
			}
		}

		A_stream.close();
		B_stream.close();
	}

	getchar();
	return 0;
}

// Using GPUVideoTranscoder class.
/*int main(int argc, char* argv[])
{
	GPUVideoTranscoder A_decoder(false, true);
	GPUVideoTranscoder B_decoder(false, true);

	for (int i = 0; i <= BYTE_FILES_FROM_0_TO; i++)
	{
		std::ifstream A_stream(FOLDER_A_PATH + std::to_string(i) + BYTE_FILES_NAME, std::ios::in | std::ios::binary);
		std::ifstream B_stream(FOLDER_B_PATH + std::to_string(i) + BYTE_FILES_NAME, std::ios::in | std::ios::binary);
		std::vector<unsigned char> A_comp;
		std::vector<unsigned char> B_comp;
		std::vector<unsigned char> A_unc[4];
		std::vector<unsigned char> B_unc[4];
		std::shared_ptr<npp::ImageNPP_8u_C3> A_un;
		std::shared_ptr<npp::ImageNPP_8u_C3> B_un;
		std::shared_ptr<npp::ImageNPP_8u_C4> A_un2;
		std::shared_ptr<npp::ImageNPP_8u_C4> B_un2;
		TranStats A_stats;
		TranStats B_stats;
		bool output_images_alpha_channel = ALPHA_CHANNEL;

		if (A_stream.good())
		{
			A_stream.seekg(0, std::ios::end);
			std::streampos length(A_stream.tellg());
			A_stream.seekg(0, std::ios::beg);
			A_comp.resize(static_cast<std::size_t>(length));
			A_stream.read((char*)(A_comp.data()), static_cast<std::size_t>(length));

			A_decoder.decode(A_comp, A_unc[0], A_un, A_un2, A_VIDEO_W, A_VIDEO_H, A_stats, 0, output_images_alpha_channel);
			A_decoder.decode(A_comp, A_unc[1], A_un, A_un2, A_VIDEO_W, A_VIDEO_H, A_stats, 1, output_images_alpha_channel);
			A_decoder.decode(A_comp, A_unc[2], A_un, A_un2, A_VIDEO_W, A_VIDEO_H, A_stats, 2, output_images_alpha_channel);
			A_decoder.decode(A_comp, A_unc[3], A_un, A_un2, A_VIDEO_W, A_VIDEO_H, A_stats, 3, output_images_alpha_channel);

			for (int j = 0; j < 4; j++)
			{
				std::string testname = FOLDER_A_PATH + std::to_string(i) + "\\" + std::to_string(j) + "_GPUVIDEOdecoded.ppm";
				if (output_images_alpha_channel)
					ImageTools::saveRGBA(A_unc[j], A_VIDEO_W, A_VIDEO_H, testname);
				else
					ImageTools::saveRGB(A_unc[j], A_VIDEO_W, A_VIDEO_H, testname);
			}
		}

		if (B_stream.good())
		{
			B_stream.seekg(0, std::ios::end);
			std::streampos length(B_stream.tellg());
			B_stream.seekg(0, std::ios::beg);
			B_comp.resize(static_cast<std::size_t>(length));
			B_stream.read((char*)(B_comp.data()), static_cast<std::size_t>(length));

			B_decoder.decode(B_comp, B_unc[0], B_un, B_un2, B_VIDEO_W, B_VIDEO_H, B_stats, 0, output_images_alpha_channel);
			B_decoder.decode(B_comp, B_unc[1], B_un, B_un2, B_VIDEO_W, B_VIDEO_H, B_stats, 1, output_images_alpha_channel);
			B_decoder.decode(B_comp, B_unc[2], B_un, B_un2, B_VIDEO_W, B_VIDEO_H, B_stats, 2, output_images_alpha_channel);
			B_decoder.decode(B_comp, B_unc[3], B_un, B_un2, B_VIDEO_W, B_VIDEO_H, B_stats, 3, output_images_alpha_channel);

			for (int j = 0; j < 4; j++)
			{
				std::string testname = FOLDER_B_PATH + std::to_string(i) + "\\" + std::to_string(j) + "_GPUVIDEOdecoded.ppm";
				if (output_images_alpha_channel)
					ImageTools::saveRGBA(B_unc[j], B_VIDEO_W, B_VIDEO_H, testname);
				else
					ImageTools::saveRGB(B_unc[j], B_VIDEO_W, B_VIDEO_H, testname);
			}
		}

		A_stream.close();
		B_stream.close();
	}

	return 0;
}*/