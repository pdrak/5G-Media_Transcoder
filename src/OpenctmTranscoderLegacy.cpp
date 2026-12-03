/**
	OpenctmTranscoderLegacy.cpp

	OpenCTM realization of MeshTranscoder compatible with old-Spacewars.

	@author Petros Drakoulis
*/

#include "OpenctmTranscoderLegacy.h"
#include <cstring>
#include "math.h"

#define n_viewpoints 4
#define entropy_coder CTM_COMPRESSION_ALGORITHM_LZ4

void OpenctmTranscoderLegacy::setQuality(
	MeshTranscoder::quality			quality
) {
	OpenctmTranscoder::setQuality(quality);

	switch (quality)
	{
	case MeshTranscoder::quality::LOW:
	{
		this->quad_att_qstep = 1.0 / (n_viewpoints * n_viewpoints);
	}
	break;
	case MeshTranscoder::quality::MID:
	{
		this->quad_att_qstep = 1.0 / (n_viewpoints * n_viewpoints * n_viewpoints);
	}
	break;
	case MeshTranscoder::quality::HIGH:
	{
		this->quad_att_qstep = 1.0 / (n_viewpoints * n_viewpoints * n_viewpoints * n_viewpoints);
	}
	}
}

void OpenctmTranscoderLegacy::encode(
	std::vector<float>& 			coords,
	std::vector<uint32_t>& 			indices,
	std::vector<float>& 			v1,
    std::vector<float>& 			v2,
    std::vector<float>& 			w,
	std::vector<unsigned char>&		buffer,
	TranStats&						stats
) {
	timer.Restart();

	std::vector<float> quad_att(4 * coords.size() / 3, 0);
	for (int i = 0; i < coords.size() / 3; i++)
	{
		quad_att[4 * i]		= (v1[i] + 1) / n_viewpoints;
		quad_att[4 * i + 1] = (v2[i] + 1) / n_viewpoints;
		quad_att[4 * i + 2] = w[i];
	}

	CTMexporter ctmExporter;
	ctmExporter.CompressionMethod(CTM_METHOD_MG2);
	ctmExporter.CompressionAlgorithm(entropy_coder);
	ctmExporter.CompressionLevel(0);

	ctmExporter.DefineMesh(coords.data(), coords.size() / 3, indices.data(), indices.size() / 3, NULL);
	ctmExporter.VertexPrecision(this->pos_qstep);
	ctmExporter.AddAttribMap(quad_att.data(), "Texture");
	ctmExporter.AttribPrecision(CTM_ATTRIB_MAP_1, this->quad_att_qstep);

	ctmExporter.SaveCustom(&customCTMSave, &buffer);

	// Update stats.
	stats.mesh_encoding_time = timer.ElapsedMs();
	stats.mesh_compressed_size = buffer.size();
	stats.mesh_original_nvert = coords.size() / 3;
	stats.mesh_compressed_bpv = 8.0 * stats.mesh_compressed_size / stats.mesh_original_nvert;
}

void OpenctmTranscoderLegacy::decode(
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
		v1[i] = floor(ctmImporter.GetFloatArray(CTM_ATTRIB_MAP_1)[4 * i] * n_viewpoints + 0.5) - 1;
		v2[i] = floor(ctmImporter.GetFloatArray(CTM_ATTRIB_MAP_1)[4 * i + 1] * n_viewpoints + 0.5) - 1;
		w[i] = ctmImporter.GetFloatArray(CTM_ATTRIB_MAP_1)[4 * i + 2];
	}

	// Update stats.
	stats.mesh_decoding_time = timer.ElapsedMs();
}