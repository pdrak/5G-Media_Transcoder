/**
	DracoTranscoder.h

	Draco realization of MeshTranscoder.

	@author Petros Drakoulis
*/

#pragma once

#include "MeshTranscoder.h"
#include "draco-master/src/draco/compression/decode.h"
#include "draco-master/src/draco/compression/encode.h"

class DracoTranscoder : public MeshTranscoder
{
protected:
	int coords_qbits;
	int draco_speed;

public:
	DracoTranscoder()
	{
		this->setQuality(MeshTranscoder::quality::VERY_HIGH);
	}

	virtual ~DracoTranscoder() {}

	virtual void setQuality(
		MeshTranscoder::quality			quality
	);

	virtual void encode(
		std::vector<float>& 			coords,
		std::vector<uint32_t>& 			indices,
		std::vector<unsigned char>&		buffer,
		TranStats&						stats
	);

	virtual void encode(
		std::vector<float>& 			coords,
		std::vector<uint32_t>& 			indices,
		std::vector<float>& 			v1,
		std::vector<float>& 			v2,
		std::vector<float>& 			w,
		std::vector<unsigned char>&		buffer,
		TranStats&						stats
	)
	{
		encode(coords, indices, buffer, stats);
	}

	virtual void decode(
		std::vector<unsigned char>& 		buffer,
		std::vector<float>&					coords,
		std::vector<uint32_t>&				indices,
		TranStats&							stats
	);

	virtual void decode(
		std::vector<unsigned char>& 		buffer,
		std::vector<float>&					coords,
		std::vector<uint32_t>&				indices,
		std::vector<float>&					v1,
		std::vector<float>&					v2,
		std::vector<float>&					w,
		TranStats&							stats
	)
	{
		decode(buffer, coords, indices, stats);
	}

	virtual mesh_codec_type getType()
	{
		return mesh_codec_type::DRACO;
	}
};