/**
	CortoTranscoder.cpp

	Corto implementation of MeshTranscoder.

	@author Petros Drakoulis
*/

#include "CortoTranscoder.h"

void CortoTranscoder::setQuality(
	MeshTranscoder::quality			quality
) {
	switch (quality)
	{
	case MeshTranscoder::quality::VERY_LOW:
		quality_setting = MeshTranscoder::quality::VERY_LOW;
		this->coords_qbits = 7;
		break;
	case MeshTranscoder::quality::LOW:
		quality_setting = MeshTranscoder::quality::LOW;
		this->coords_qbits = 8;
		break;
	case MeshTranscoder::quality::MID:
		quality_setting = MeshTranscoder::quality::MID;
		this->coords_qbits = 9;
		break;
	case MeshTranscoder::quality::MID_HIGH:
		quality_setting = MeshTranscoder::quality::MID_HIGH;
		this->coords_qbits = 10;
		break;
	case MeshTranscoder::quality::HIGH:
		quality_setting = MeshTranscoder::quality::HIGH;
		this->coords_qbits = 11;
		break;
	case MeshTranscoder::quality::VERY_HIGH:
		quality_setting = MeshTranscoder::quality::VERY_HIGH;
		this->coords_qbits = 12;
		break;
	}
}

void CortoTranscoder::encode(
    std::vector<float>& 		    coords,
    std::vector<uint32_t>& 	        indices,
	std::vector<unsigned char>&		buffer,
	TranStats&						stats
) {
	timer.Restart();

	crt::Encoder encoder(coords.size() / 3, indices.size() / 3);

	encoder.addPositionsBits(coords.data(), indices.data(), this->coords_qbits);

	encoder.encode();

	// Copy internal buffer to external vector.
	buffer.resize(encoder.stream.size());
	memcpy(buffer.data(), encoder.stream.data(), encoder.stream.size());

	// Update stats.
	stats.mesh_encoding_time = timer.ElapsedUs();
	stats.mesh_compressed_size = encoder.stream.size();
	stats.mesh_original_nvert = coords.size() / 3;
	stats.mesh_compressed_bpv = 8.0 * stats.mesh_compressed_size / stats.mesh_original_nvert;
}

void CortoTranscoder::decode(
	std::vector<unsigned char>& 		buffer,
	std::vector<float>&					coords,
	std::vector<uint32_t>&				indices,
	TranStats&							stats
) {
	timer.Restart();

	crt::Decoder decoder(buffer.size(), buffer.data());

	coords.resize(decoder.nvert * 3);
	decoder.setPositions(coords.data());

	indices.resize(decoder.nface * 3);
	decoder.setIndex(indices.data());

	decoder.decode();

	// Update stats.
	stats.mesh_decoding_time = timer.ElapsedUs();
}