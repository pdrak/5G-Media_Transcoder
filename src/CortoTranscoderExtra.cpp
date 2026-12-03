/**
	CortoTranscoderExtra.cpp

	Corto realization of MeshTranscoder with Attributes.

	@author Petros Drakoulis
*/

#include "CortoTranscoderExtra.h"

#define corto_attribute_strategy crt::VertexAttribute::Strategy::CORRELATED

void CortoTranscoderExtra::setQuality(
	MeshTranscoder::quality			quality
) {
	CortoTranscoder::setQuality(quality);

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

void CortoTranscoderExtra::encode(
    std::vector<float>& 		    coords,
    std::vector<uint32_t>& 	        indices,
    std::vector<float>& 		    v1,
    std::vector<float>& 		    v2,
    std::vector<float>& 		    w,
	std::vector<unsigned char>&		buffer,
	TranStats&						stats
) {
	timer.Restart();

	crt::Encoder encoder(coords.size() / 3, indices.size() / 3);

	encoder.addPositionsBits(coords.data(), indices.data(), this->coords_qbits);
	encoder.addAttribute("v1", reinterpret_cast<const char*>(v1.data()), crt::VertexAttribute::Format::FLOAT, 1, this->v_qstep, corto_attribute_strategy);
	encoder.addAttribute("v2", reinterpret_cast<const char*>(v2.data()), crt::VertexAttribute::Format::FLOAT, 1, this->v_qstep, corto_attribute_strategy);
	encoder.addAttribute("w", reinterpret_cast<const char*>(w.data()), crt::VertexAttribute::Format::FLOAT, 1, this->w_qstep, corto_attribute_strategy);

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

void CortoTranscoderExtra::decode(
	std::vector<unsigned char>& 		buffer,
	std::vector<float>&					coords,
	std::vector<uint32_t>&				indices,
	std::vector<float>&					v1,
	std::vector<float>&					v2,
	std::vector<float>&					w,
	TranStats&							stats
) {
	timer.Restart();

	crt::Decoder decoder(buffer.size(), buffer.data());

	coords.resize(decoder.nvert * 3);
	decoder.setPositions(coords.data());

	indices.resize(decoder.nface * 3);
	decoder.setIndex(indices.data());

	v1.resize(decoder.nvert);
	decoder.setAttribute("v1", reinterpret_cast<char*>(v1.data()), crt::VertexAttribute::Format::FLOAT);

	v2.resize(decoder.nvert);
	decoder.setAttribute("v2", reinterpret_cast<char*>(v2.data()), crt::VertexAttribute::Format::FLOAT);

	w.resize(decoder.nvert);
	decoder.setAttribute("w", reinterpret_cast<char*>(w.data()), crt::VertexAttribute::Format::FLOAT);

	decoder.decode();

	// Update stats.
	stats.mesh_decoding_time = timer.ElapsedUs();
}