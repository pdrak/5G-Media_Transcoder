/**
	DracoTranscoderExtra.h

	Draco realization of MeshTranscoder with Attributes.

	@author Petros Drakoulis
*/

#pragma once

#include "DracoTranscoder.h"

class DracoTranscoderExtra final : public DracoTranscoder
{
	int w_qbits;

public:
	DracoTranscoderExtra()
	{
		this->setQuality(MeshTranscoder::quality::VERY_HIGH);
	}

	virtual ~DracoTranscoderExtra() {}

	virtual void setQuality(
		MeshTranscoder::quality			quality
	);

	virtual void encode(
		std::vector<float>& 			coords,
		std::vector<uint32_t>& 			indices,
		std::vector<float>& 			v1,
		std::vector<float>& 			v2,
		std::vector<float>& 			w,
		std::vector<unsigned char>&		buffer,
		TranStats&						stats
	);

	virtual void decode(
		std::vector<unsigned char>& 	buffer,
		std::vector<float>&				coords,
		std::vector<uint32_t>&			indices,
		std::vector<float>&				v1,
		std::vector<float>&				v2,
		std::vector<float>&				w,
		TranStats&						stats
	);
};
