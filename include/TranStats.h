/**
	TranStats.h

	Class for storing and managing transcoding stats.

	@author Petros Drakoulis
*/

#pragma once

#include <cstdint>

#define max_n_viewpoints 4

class TranStats final
{
	static int32_t				last_issued_serial_number;
	int32_t						serial_number = -1;

public:
	int64_t						mesh_encoding_time = 0;
	double						mesh_compressed_bpv = 0;
	int32_t						mesh_compressed_size = 0;
	int32_t						mesh_original_nvert = 0;
	int64_t						mesh_decoding_time = 0;
	int64_t						image_encoding_time[max_n_viewpoints] = { 0 };
	double						image_compressed_bpp[max_n_viewpoints] = { 0 };
	int32_t						image_compressed_size[max_n_viewpoints] = { 0 };
	int32_t						image_compressed_npix[max_n_viewpoints] = { 0 };
	int64_t						image_decoding_time[max_n_viewpoints] = { 0 };

	TranStats()
	{
		this->serial_number = ++last_issued_serial_number;
	}

	~TranStats() {}

	int32_t getLast_issued_serial_number() { return last_issued_serial_number; }

	int32_t getSerial_number() { return serial_number; }
};