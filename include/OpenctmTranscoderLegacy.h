/**
	OpenctmTranscoderLegacy.h

	OpenCTM realization of MeshTranscoder compatible with old-Spacewars.

	@author Petros Drakoulis
*/

#pragma once

#include "OpenctmTranscoder.h"

class OpenctmTranscoderLegacy final : public OpenctmTranscoder
{
	float quad_att_qstep;

public:
	OpenctmTranscoderLegacy()
	{
		this->setQuality(MeshTranscoder::quality::HIGH);
	}

	virtual ~OpenctmTranscoderLegacy() {}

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