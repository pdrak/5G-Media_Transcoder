/**
	images_comp_type.h

	Class for enumerating image codec types.

	@author Petros Drakoulis
*/

#pragma once

enum class images_comp_type : std::size_t
{
	JPEG = 0,
	PNG = 1,
	VIDEO = 2
};