/**
NanoToVec.h

Manipulates NanoMesh objects to extract their data as vectors.

@author Petros Drakoulis
*/

#include "NanoToVec.h"

NanoToVec::NanoToVec(
	Nano3D::Mesh& const		in,
	std::vector<float>&		coords,
	std::vector<uint32_t>&	indices
) {
	coords.resize(in.numV() * 3);
	for (int i = 0; i < in.numV(); i++)
	{
		Nano3D::Vec3Df temp = in.pos(i);
		coords[i * 3] = temp[0];
		coords[i * 3 + 1] = temp[1];
		coords[i * 3 + 2] = temp[2];
	}

	indices.resize(in.numT() * 3);
	memcpy(indices.data(), in.triangles(), in.numT() * 3 * sizeof(uint32_t));
}