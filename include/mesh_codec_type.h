/**
	mesh_codec_type.h

	Class for enumerating mesh codec types.

	@author Petros Drakoulis
*/

#pragma once

enum class mesh_codec_type : std::size_t
{
	CTM = 0,
	DRACO = 1,
	CORTO = 2
};