/**
	OpenctmTranscoder.h

	OpenCTM realization of MeshTranscoder.

	@author Petros Drakoulis
*/

#pragma once

#define OPENCTM_STATIC

#include "MeshTranscoder.h"
#include "OpenCTM-1.0.3-Mod/lib/openctm.h"
#include "customCTMLoadBuffer.h"

CTMuint CTMCALL customCTMSave(const void * aBuf, CTMuint aCount, void * aUserData);
CTMuint CTMCALL customCTMLoad(void * aBuf, CTMuint aCount, void * aUserData);

class OpenctmTranscoder : public MeshTranscoder
{
protected:
	float pos_qstep;

public:
	OpenctmTranscoder()
	{
		this->setQuality(MeshTranscoder::quality::VERY_HIGH);
	}

	virtual ~OpenctmTranscoder() {}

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
		std::vector<unsigned char>& 	buffer,
		std::vector<float>&				coords,
		std::vector<uint32_t>&			indices,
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
	)
	{
		decode(buffer, coords, indices, stats);
	}

	virtual mesh_codec_type getType()
	{
		return mesh_codec_type::CTM;
	}
};