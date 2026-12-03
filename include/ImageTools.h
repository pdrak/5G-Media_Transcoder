/**
	ImageTools.h

	Handles various image opperations.

	@author Petros Drakoulis
*/

#pragma once

#include <fstream>
#include <vector>

class ImageTools final
{
public:
	static void inline BGRAtoRGBA(const std::vector<unsigned char>& bgra, std::vector<unsigned char>& rgba)
	{
		rgba.resize(bgra.size());
		
		for(int i = 0; i < bgra.size(); i += 4)
		{
			rgba[i]		= bgra[i + 2];
			rgba[i + 1] = bgra[i + 1];
			rgba[i + 2] = bgra[i];
			rgba[i + 3] = 0xff; // alpha channel opacity
		}
	}
	
	static void inline BGRAtoRGB(const std::vector<unsigned char>& bgra, std::vector<unsigned char>& rgb)
	{
		rgb.resize(bgra.size() * 0.75);
		
		for(int i = 0, j = 0; i < bgra.size(); i += 4)
		{
			rgb[j++] = bgra[i + 2];
			rgb[j++] = bgra[i + 1];
			rgb[j++] = bgra[i];
		}
	}
	
	static void inline RGBAtoRGB(const std::vector<unsigned char>& rgba, std::vector<unsigned char>& rgb)
	{
		rgb.resize(rgba.size() * 0.75);
		
		for(int i = 0, j = 0; i < rgba.size(); i += 4)
		{
			rgb[j++] = rgba[i];
			rgb[j++] = rgba[i + 1];
			rgb[j++] = rgba[i + 2];
		}
	}
	
	static void inline NonInterleavedBGRAtoRGB(const std::vector<unsigned char>& bgra, std::vector<unsigned char>& rgb)
	{
		rgb.resize(bgra.size() * 0.75);
		
		for(int channel = 0, i = 0; channel < 3; channel++)
			for(int pixel = 0 + channel; pixel < bgra.size(); pixel += 4)
				rgb[i++] = bgra[pixel];
				
	}
	
	static void inline saveRGBA(std::vector<unsigned char>& rgba, uint32_t width, uint32_t height, const std::string& path)
	{
		// Convert to RGB
		std::vector<unsigned char> rgb;
		RGBAtoRGB(rgba, rgb);

		// Save RGB
		saveRGB(rgb, width, height, path);
	}
	
	static void inline saveRGB(std::vector<unsigned char>& rgb, uint32_t width, uint32_t height, const std::string& path)
	{
		// Write PPM
		std::ofstream outFile;
		outFile.open(path.c_str(), std::ios::binary);

		outFile << "P6" << "\n"
				<< width << " " << height << "\n"
				<< "255\n";

		outFile.write((char*) rgb.data(), rgb.size());
	}
};