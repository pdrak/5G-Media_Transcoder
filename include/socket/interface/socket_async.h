#pragma once

#include "socket/interface/socket.h"
#include "socket/interface/netmem.h"
#include "rx/rx.hpp"

namespace netcore
{
	class socket_async : public socket
	{
	protected:
		socket_async() { };
	public:
		virtual uint64_t internal_buffer_size_in_bytes() = 0;
		virtual void send_data_async(const void* data, uint64_t bytes_size) = 0;

		virtual rxcpp::observable<unit_t> on_connected() = 0;
		virtual rxcpp::observable<unit_t> on_connection_failed() = 0;
		virtual rxcpp::observable<unit_t> on_disconnected() = 0;

		virtual rxcpp::observable<const cnetmem_ptr> on_received_data() = 0;
	};
}