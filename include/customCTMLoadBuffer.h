/**
	customCTMLoadBuffer.h

	OpenCTM struct for Buffer Loading.

	@author Petros Drakoulis
*/

#pragma once

#include <vector>

struct customCTMLoadBuffer
{
	size_t cursor;
	const std::vector<unsigned char>* buffer;

	customCTMLoadBuffer(const std::vector<unsigned char>* buffer)
	{
		this->buffer = buffer;
		this->cursor = 0;
	}
};