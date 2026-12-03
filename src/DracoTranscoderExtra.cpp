/**
	DracoTranscoderExtra.h

	Draco realization of MeshTranscoder with Attributes.

	@author Petros Drakoulis
*/

#include "DracoTranscoderExtra.h"

void DracoTranscoderExtra::setQuality(
	MeshTranscoder::quality			quality
) {
	DracoTranscoder::setQuality(quality);

	switch (quality)
	{
	case MeshTranscoder::quality::VERY_LOW:
		this->w_qbits = 3;
		break;
	case MeshTranscoder::quality::LOW:
		this->w_qbits = 4;
		break;
	case MeshTranscoder::quality::MID:
		this->w_qbits = 5;
		break;
	case MeshTranscoder::quality::MID_HIGH:
		this->w_qbits = 6;
		break;
	case MeshTranscoder::quality::HIGH:
		this->w_qbits = 7;
		break;
	case MeshTranscoder::quality::VERY_HIGH:
		this->w_qbits = 8;
		break;
	}
}

void DracoTranscoderExtra::encode(
	std::vector<float>& 			coords,
	std::vector<uint32_t>& 			indices,
	std::vector<float>& 			v1,
	std::vector<float>& 			v2,
	std::vector<float>& 			w,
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

	draco::GeometryAttribute va2;
	va2.Init(draco::GeometryAttribute::TEX_COORD, nullptr, 2, draco::DT_INT8, false, sizeof(char) * 2, 0);
	int att_id2 = out_point_cloud.AddAttribute(va2, true, coords.size() / 3);
	for (draco::PointIndex::ValueType i = 0; i < coords.size() / 3; i++)
	{
		std::array<char, 2> val;
		val[0] = v1[i];
		val[1] = v2[i];
		out_point_cloud.attribute(att_id2)->SetAttributeValue(draco::AttributeValueIndex(i), &val[0]);
	}

	encoder.SetAttributeQuantization(draco::GeometryAttribute::GENERIC, this->w_qbits);
	draco::GeometryAttribute va3;
	va3.Init(draco::GeometryAttribute::GENERIC, nullptr, 1, draco::DT_FLOAT32, false, sizeof(float) * 1, 0);
	int att_id3 = out_point_cloud.AddAttribute(va3, true, coords.size() / 3);
	for (draco::PointIndex::ValueType i = 0; i < coords.size() / 3; i++)
	{
		std::array<float, 1> val;
		val[0] = w[i];
		out_point_cloud.attribute(att_id3)->SetAttributeValue(draco::AttributeValueIndex(i), &val[0]);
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

void DracoTranscoderExtra::decode(
	std::vector<unsigned char>& 		buffer,
	std::vector<float>&					coords,
	std::vector<uint32_t>&				indices,
	std::vector<float>&					v1,
	std::vector<float>&					v2,
	std::vector<float>&					w,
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
	int v_id = statusor.value().get()->GetNamedAttributeId(draco::GeometryAttribute::TEX_COORD);
	draco::PointAttribute* v_ptr = statusor.value().get()->attribute(v_id);
	v1.reserve(statusor.value()->num_points());
	v2.reserve(statusor.value()->num_points());
	int w_id = statusor.value().get()->GetNamedAttributeId(draco::GeometryAttribute::GENERIC);
	draco::PointAttribute* w_ptr = statusor.value().get()->attribute(w_id);
	w.reserve(statusor.value()->num_points());
	for (draco::PointIndex v(0); v < statusor.value()->num_points(); v++)
	{
		coords.push_back(reinterpret_cast<float*>(ver_ptr->GetAddress(ver_ptr->mapped_index(v)))[0]);
		coords.push_back(reinterpret_cast<float*>(ver_ptr->GetAddress(ver_ptr->mapped_index(v)))[1]);
		coords.push_back(reinterpret_cast<float*>(ver_ptr->GetAddress(ver_ptr->mapped_index(v)))[2]);
		v1.push_back(reinterpret_cast<char*>(v_ptr->GetAddress(v_ptr->mapped_index(v)))[0]);
		v2.push_back(reinterpret_cast<char*>(v_ptr->GetAddress(v_ptr->mapped_index(v)))[1]);
		w.push_back(reinterpret_cast<float*>(w_ptr->GetAddress(w_ptr->mapped_index(v)))[0]);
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