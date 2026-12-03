/**
	images_processing_unit.h

	Class for enumerating images processing unit.

	@author Petros Drakoulis
*/

#pragma once

enum class images_processing_unit : int
{
	CPU = 0,
	CPU_SIMD_ACCELERATED = 1,
	GPU_CUDA = 2
};