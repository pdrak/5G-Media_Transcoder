/**
	NanoToVec.h

	Manipulates NanoMesh objects to extract their data as vectors.

	@author Petros Drakoulis
*/

#pragma once

#include "Mesh.h"

class NanoToVec final
{
public:
	NanoToVec(
		Nano3D::Mesh& const		in,
		std::vector<float>&		coords,
		std::vector<uint32_t>&	indices
	) final;
};