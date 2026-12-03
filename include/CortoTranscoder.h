/**
	CortoTranscoder.h

	Corto realization of MeshTranscoder.

	@author Petros Drakoulis
*/

#pragma once

#include "MeshTranscoder.h"
#include "corto-master/src/encoder.h"
#include "corto-master/src/decoder.h"

class CortoTranscoder : public MeshTranscoder
{
protected:
	int coords_qbits;

public:
	CortoTranscoder()
	{
		this->setQuality(MeshTranscoder::quality::VERY_HIGH);
	}

	virtual ~CortoTranscoder() {}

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
		return mesh_codec_type::CORTO;
	}
};