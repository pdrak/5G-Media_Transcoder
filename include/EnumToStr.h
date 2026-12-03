/**
	EnumToStr.h

	Class for converting solution's enumerations to strings.

	@author Petros Drakoulis
*/

#pragma once

#include "images_comp_type.h"
#include "images_processing_unit.h"
#include "ImageTranscoder.h"
#include "mesh_codec_type.h"
#include "MeshTranscoder.h"

class EnumToStr final
{
public:
	static std::string images_comp_type(images_comp_type toConvert)
	{
		switch (static_cast<std::size_t>(toConvert))
		{
		case 0:
			return "JPEG";
		case 1:
			return "PNG";
		case 2:
			return "VIDEO";
		}
	}

	static std::string images_processing_unit(images_processing_unit toConvert)
	{
		switch (static_cast<int>(toConvert))
		{
		case 0:
			return "CPU";
		case 1:
			return "CPU SIMD ACCELERATED";
		case 2:
			return "GPU CUDA";
		}
	}

	static std::string mesh_codec_type(mesh_codec_type toConvert)
	{
		switch (static_cast<std::size_t>(toConvert))
		{
		case 0:
			return "CTM";
		case 1:
			return "DRACO";
		case 2:
			return "CORTO";
		case 3:
			return "MPEG";
		}
	}

	static std::string quality(MeshTranscoder::quality toConvert)
	{
		switch (static_cast<int>(toConvert))
		{
		case 0:
			return "VERY LOW";
		case 1:
			return "LOW";
		case 2:
			return "MID";
		case 3:
			return "HIGH";
		case 4:
			return "VERY HIGH";
		}
	}

	static std::string quality(ImageTranscoder::quality toConvert)
	{
		switch (static_cast<int>(toConvert))
		{
		case 0:
			return "VERY LOW";
		case 1:
			return "LOW";
		case 2:
			return "MID";
		case 3:
			return "HIGH";
		case 4:
			return "VERY HIGH";
		}
	}
	
	static std::string textures_codec(int toConvert)
	{
		switch (toConvert)
		{
		case 0:
			return "JPEG CPU SIMD";
		case 1:
			return "JPEG GPU CUDA";
		case 2:
			return "VIDEO GPU CUDA";
		}
	}
};