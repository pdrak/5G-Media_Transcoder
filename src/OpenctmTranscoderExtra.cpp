/**
	OpenctmTranscoderExtra.cpp

	OpenCTM realization of MeshTranscoder with Attributes.

	@author Petros Drakoulis
*/

#include "OpenctmTranscoderExtra.h"
#include "math.h"
#include <cstring>

#define entropy_coder CTM_COMPRESSION_ALGORITHM_LZ4

void OpenctmTranscoderExtra::setQuality(
	MeshTranscoder::quality			quality
) {
	OpenctmTranscoder::setQuality(quality);

	switch (quality)
	{
	case MeshTranscoder::quality::VERY_LOW:
		this->w_qstep = 1.0 / pow(2, 3);
		break;
	case MeshTranscoder::quality::LOW:
		this->w_qstep = 1.0 / pow(2, 4);
		break;
	case MeshTranscoder::quality::MID:
		this->w_qstep = 1.0 / pow(2, 5);
		break;
	case MeshTranscoder::quality::MID_HIGH:
		this->w_qstep = 1.0 / pow(2, 6);
		break;
	case MeshTranscoder::quality::HIGH:
		this->w_qstep = 1.0 / pow(2, 7);
		break;
	case MeshTranscoder::quality::VERY_HIGH:
		this->w_qstep = 1.0 / pow(2, 8);
		break;
	}
}

void OpenctmTranscoderExtra::encode(
	std::vector<float>& 			coords,
	std::vector<uint32_t>& 			indices,
	std::vector<float>& 			v1,
	std::vector<float>& 			v2,
	std::vector<float>& 			w,
	std::vector<unsigned char>&		buffer,
	TranStats&						stats
) {
	timer.Restart();

	std::vector<float> quad_v(4 * coords.size() / 3, 0);
	std::vector<float> quad_w(4 * coords.size() / 3, 0);
	for (int i = 0; i < coords.size() / 3; i++)
	{
		quad_v[4 * i] = v1[i];
		quad_v[4 * i + 1] = v2[i];
		quad_w[4 * i] = w[i];
	}

	CTMexporter ctmExporter;
	ctmExporter.CompressionMethod(CTM_METHOD_MG2);
	ctmExporter.CompressionAlgorithm(entropy_coder);
	ctmExporter.CompressionLevel(0);

	ctmExporter.DefineMesh(coords.data(), coords.size() / 3, indices.data(), indices.size() / 3, NULL);
	ctmExporter.VertexPrecision(this->pos_qstep);
	ctmExporter.AddAttribMap(quad_v.data(), "quad_v");
	ctmExporter.AttribPrecision(CTM_ATTRIB_MAP_1, v_qstep);
	ctmExporter.AddAttribMap(quad_w.data(), "quad_w");
	ctmExporter.AttribPrecision(CTM_ATTRIB_MAP_2, w_qstep);

	ctmExporter.SaveCustom(&customCTMSave, &buffer);

	// Update stats.
	stats.mesh_encoding_time = timer.ElapsedUs();
	stats.mesh_compressed_size = buffer.size();
	stats.mesh_original_nvert = coords.size() / 3;
	stats.mesh_compressed_bpv = 8.0 * stats.mesh_compressed_size / stats.mesh_original_nvert;
}

void OpenctmTranscoderExtra::decode(
	std::vector<unsigned char>& 		buffer,
	std::vector<float>&					coords,
	std::vector<uint32_t>&				indices,
	std::vector<float>&					v1,
	std::vector<float>&					v2,
	std::vector<float>&					w,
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

	v1.resize(ctmImporter.GetInteger(CTM_VERTEX_COUNT));
	v2.resize(ctmImporter.GetInteger(CTM_VERTEX_COUNT));
	w.resize(ctmImporter.GetInteger(CTM_VERTEX_COUNT));
	for (int i = 0; i < ctmImporter.GetInteger(CTM_VERTEX_COUNT); i++)
	{
		v1[i] = ctmImporter.GetFloatArray(CTM_ATTRIB_MAP_1)[4 * i];
		v2[i] = ctmImporter.GetFloatArray(CTM_ATTRIB_MAP_1)[4 * i + 1];
		w[i] = ctmImporter.GetFloatArray(CTM_ATTRIB_MAP_2)[4 * i];
	}

	// Update stats.
	stats.mesh_decoding_time = timer.ElapsedUs();
}