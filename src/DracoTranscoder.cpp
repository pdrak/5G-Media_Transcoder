/**
	DracoTranscoder.cpp

	Draco implementation of MeshTranscoder.

	@author Petros Drakoulis
*/

#include "DracoTranscoder.h"

void DracoTranscoder::setQuality(
	MeshTranscoder::quality			quality
) {
	switch (quality)
	{
	case MeshTranscoder::quality::VERY_LOW:
		quality_setting = MeshTranscoder::quality::VERY_LOW;
		this->coords_qbits = 7;
		this->draco_speed = 7;
		break;
	case MeshTranscoder::quality::LOW:
		quality_setting = MeshTranscoder::quality::LOW;
		this->coords_qbits = 8;
		this->draco_speed = 7;
		break;
	case MeshTranscoder::quality::MID:
		quality_setting = MeshTranscoder::quality::MID;
		this->coords_qbits = 9;
		this->draco_speed = 7;
		break;
	case MeshTranscoder::quality:: MID_HIGH:
		quality_setting = MeshTranscoder::quality::MID_HIGH;
		this->coords_qbits = 10;
		this->draco_speed = 7;
		break;
	case MeshTranscoder::quality::HIGH:
		quality_setting = MeshTranscoder::quality::HIGH;
		this->coords_qbits = 11;
		this->draco_speed = 7;
		break;
	case MeshTranscoder::quality::VERY_HIGH:
		quality_setting = MeshTranscoder::quality::VERY_HIGH;
		this->coords_qbits = 12;
		this->draco_speed = 7;
		break;
	}
}

void DracoTranscoder::encode(
	std::vector<float>& 			coords,
	std::vector<uint32_t>& 			indices,
	std::vector<unsigned char>&		buffer,
	TranStats&						stats
) {
	timer.Restart();

	draco::Mesh out_point_cloud;
	out_point_cloud.set_num_points(coords.size() / 3);
	draco::Encoder encoder;
	encoder.SetSpeedOptions(draco_speed, draco_speed);

	encoder.SetAttributeQuantization(draco::GeometryAttribute::POSITION, this->coords_qbits);
	draco::GeometryAttribute va;
	va.Init(draco::GeometryAttribute::POSITION, nullptr, 3, draco::DT_FLOAT32, false, sizeof(float) * 3, 0);
	int att_id = out_point_cloud.AddAttribute(va, true, coords.size() / 3);
	for (draco::PointIndex::ValueType i = 0; i < coords.size() / 3; i++)
	{
		std::array<float, 3> val;
		val[0] = coords[3 * i];
		val[1] = coords[3 * i + 1];
		val[2] = coords[3 * i + 2];
		out_point_cloud.attribute(att_id)->SetAttributeValue(draco::AttributeValueIndex(i), &val[0]);
	}

	out_point_cloud.SetNumFaces(indices.size() / 3);
	draco::Mesh::Face face;
	draco::FaceIndex face_index(0);
	for (int i = 0; i < indices.size() / 3; i++)
	{
		face[0] = indices[3 * i];
		face[1] = indices[3 * i + 1];
		face[2] = indices[3 * i + 2];
		out_point_cloud.SetFace(face_index, face);
		face_index++;
	}

	draco::EncoderBuffer encoderbuffer;
	encoder.EncodeMeshToBuffer(out_point_cloud, &encoderbuffer);

	// Copy internal buffer to external vector.
	buffer.resize(encoderbuffer.size());
	memcpy(buffer.data(), encoderbuffer.data(), encoderbuffer.size());

	// Update stats.
	stats.mesh_encoding_time = timer.ElapsedUs();
	stats.mesh_compressed_size = encoderbuffer.size();
	stats.mesh_original_nvert = coords.size() / 3;
	stats.mesh_compressed_bpv = 8.0 * stats.mesh_compressed_size / stats.mesh_original_nvert;
}

void DracoTranscoder::decode(
	std::vector<unsigned char>& 		buffer,
	std::vector<float>&					coords,
	std::vector<uint32_t>&				indices,
	TranStats&							stats
) {
	timer.Restart();

	draco::DecoderBuffer decoderbuffer;
	decoderbuffer.Init(reinterpret_cast<const char*>(buffer.data()), buffer.size());
	draco::Decoder decoder;

	auto statusor = decoder.DecodeMeshFromBuffer(&decoderbuffer);

	int ver_id = statusor.value().get()->GetNamedAttributeId(draco::GeometryAttribute::POSITION);
	draco::PointAttribute* ver_ptr = statusor.value().get()->attribute(ver_id);
	coords.reserve(statusor.value()->num_points() * 3);
	for (draco::PointIndex v(0); v < statusor.value()->num_points(); v++)
	{
		coords.push_back(reinterpret_cast<float*>(ver_ptr->GetAddress(ver_ptr->mapped_index(v)))[0]);
		coords.push_back(reinterpret_cast<float*>(ver_ptr->GetAddress(ver_ptr->mapped_index(v)))[1]);
		coords.push_back(reinterpret_cast<float*>(ver_ptr->GetAddress(ver_ptr->mapped_index(v)))[2]);
	}

	indices.reserve(statusor.value()->num_faces() * 3);
	for (draco::FaceIndex f(0); f < statusor.value()->num_faces(); f++)
	{
		indices.push_back(statusor.value()->face(f)[0].value());
		indices.push_back(statusor.value()->face(f)[1].value());
		indices.push_back(statusor.value()->face(f)[2].value());
	}

	// Update stats.
	stats.mesh_decoding_time = timer.ElapsedUs();
}