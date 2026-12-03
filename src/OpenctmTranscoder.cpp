/**
	OpenctmTranscoder.cpp

	OpenCTM realization of MeshTranscoder.

	@author Petros Drakoulis
*/

#include "OpenctmTranscoder.h"
#include <cstring>
#include "math.h"

#define entropy_coder CTM_COMPRESSION_ALGORITHM_LZ4

CTMuint CTMCALL customCTMSave(const void * aBuf, CTMuint aCount, void * aUserData)
{
	std::vector<unsigned char>* buffer = reinterpret_cast<std::vector<unsigned char>*>(aUserData);

	if (aCount > 0)
	{
		size_t old_size = buffer->size();
		buffer->resize(old_size + aCount);
		memcpy(buffer->data() + old_size, aBuf, aCount);
	}

	return aCount;
}

CTMuint CTMCALL customCTMLoad(void * aBuf, CTMuint aCount, void * aUserData)
{
	customCTMLoadBuffer* newbuffer = reinterpret_cast<customCTMLoadBuffer*>(aUserData);

	memcpy(aBuf, newbuffer->buffer->data() + newbuffer->cursor, aCount);
	newbuffer->cursor += aCount;

	return aCount;
}

void OpenctmTranscoder::setQuality(
	MeshTranscoder::quality			quality
) {
	switch (quality)
	{
	case MeshTranscoder::quality::VERY_LOW:
		quality_setting = MeshTranscoder::quality::VERY_LOW;
		this->pos_qstep = 1.0 / pow(2, 7);
		break;
	case MeshTranscoder::quality::LOW:
		quality_setting = MeshTranscoder::quality::LOW;
		this->pos_qstep = 1.0 / pow(2, 8);
		break;
	case MeshTranscoder::quality::MID:
		quality_setting = MeshTranscoder::quality::MID;
		this->pos_qstep = 1.0 / pow(2, 9);
		break;
	case MeshTranscoder::quality::MID_HIGH:
		quality_setting = MeshTranscoder::quality::MID_HIGH;
		this->pos_qstep = 1.0 / pow(2, 10);
		break;
	case MeshTranscoder::quality::HIGH:
		quality_setting = MeshTranscoder::quality::HIGH;
		this->pos_qstep = 1.0 / pow(2, 11);
		break;
	case MeshTranscoder::quality::VERY_HIGH:
		quality_setting = MeshTranscoder::quality::VERY_HIGH;
		this->pos_qstep = 1.0 / pow(2, 12);
		break;
	}
}

void OpenctmTranscoder::encode(
	std::vector<float>& 			coords,
	std::vector<uint32_t>& 			indices,
	std::vector<unsigned char>&		buffer,
	TranStats&						stats
) {
	timer.Restart();

	CTMexporter ctmExporter;
	ctmExporter.CompressionMethod(CTM_METHOD_MG2);
	ctmExporter.CompressionAlgorithm(entropy_coder);
	ctmExporter.CompressionLevel(0);

	ctmExporter.DefineMesh(coords.data(), coords.size() / 3, indices.data(), indices.size() / 3, NULL);
	ctmExporter.VertexPrecision(this->pos_qstep);

	ctmExporter.SaveCustom(&customCTMSave, &buffer);

	// Update stats.
	stats.mesh_encoding_time = timer.ElapsedUs();
	stats.mesh_compressed_size = buffer.size();
	stats.mesh_original_nvert = coords.size() / 3;
	stats.mesh_compressed_bpv = 8.0 * stats.mesh_compressed_size / stats.mesh_original_nvert;
}

void OpenctmTranscoder::decode(
	std::vector<unsigned char>& 		buffer,
	std::vector<float>&					coords,
	std::vector<uint32_t>&				indices,
	TranStats&							stats
) {
	timer.Restart();

	CTMimporter ctmImporter;
	customCTMLoadBuffer newbuffer(&buffer);
	ctmImporter.LoadCustom(&customCTMLoad, &newbuffer);

	coords.resize(ctmImporter.GetInteger(CTM_VERTEX_COUNT) * 3);
	memcpy(coords.data(), ctmImporter.GetFloatArray(CTM_VERTICES), ctmImporter.GetInteger(CTM_VERTEX_COUNT) * 3 * sizeof(float));

	indices.resize(ctmImporter.GetInteger(CTM_TRIANGLE_COUNT) * 3);
	memcpy(indices.data(), ctmImporter.GetIntegerArray(CTM_INDICES), ctmImporter.GetInteger(CTM_TRIANGLE_COUNT) * 3 * sizeof(uint32_t));

	// Update stats.
	stats.mesh_decoding_time = timer.ElapsedUs();
}