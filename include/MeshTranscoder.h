/**
	MeshTranscoder.h

	All kinds of mesh transcoders must obey this interface.

	@author Petros Drakoulis
*/

#pragma once

#include <vector>
#include "StopWatch.h"
#include "TranStats.h"
#include "mesh_codec_type.h"

class MeshTranscoder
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
	MeshTranscoder::quality quality_setting;

public:
	virtual void setQuality(
		MeshTranscoder::quality			quality
	) = 0;

	MeshTranscoder::quality getQuality()
	{
		return quality_setting;
	}

	virtual void encode(
		std::vector<float>& 			coords,
		std::vector<uint32_t>& 			indices,
		std::vector<unsigned char>&		buffer,
		TranStats&						stats
	) = 0;

	virtual void encode(
		std::vector<float>& 			coords,
		std::vector<uint32_t>& 			indices,
		std::vector<float>& 			v1,
		std::vector<float>& 			v2,
		std::vector<float>& 			w,
		std::vector<unsigned char>&		buffer,
		TranStats&						stats
	) = 0;

	virtual void decode(
		std::vector<unsigned char>& 	buffer,
		std::vector<float>&				coords,
		std::vector<uint32_t>&			indices,
		TranStats&						stats
	) = 0;

	virtual void decode(
		std::vector<unsigned char>& 	buffer,
		std::vector<float>&				coords,
		std::vector<uint32_t>&			indices,
		std::vector<float>&				v1,
		std::vector<float>&				v2,
		std::vector<float>&				w,
		TranStats&						stats
	) = 0;

	virtual mesh_codec_type getType() = 0;

	virtual ~MeshTranscoder() {} // Evil memory leak without it!
};