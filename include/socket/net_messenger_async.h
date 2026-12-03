#pragma once

#include "rx/rx.hpp"
#include "socket/spimpl.h"
#include "socket/interface/socket_async.h"
#include "socket/interface/netmem.h"

namespace netutils
{	
	class net_messenger_async final : public std::enable_shared_from_this<net_messenger_async>
	{
	private:
		net_messenger_async(std::shared_ptr<netcore::socket_async> client_socket);
		
	public:
		static std::shared_ptr<net_messenger_async> create(std::shared_ptr<netcore::socket_async> client_socket);

		net_messenger_async(const net_messenger_async& other) = delete;
		net_messenger_async(net_messenger_async&& other) = delete;
		net_messenger_async& operator=(const net_messenger_async& other) = delete;

		void set_enable_buffer_limit(bool val);
		bool is_buffer_limit_enabled() const;
		void set_internal_buffer_size_limit(uint64_t size_in_bytes);
		uint64_t get_internal_buffer_size_limit() const;
		void send_data_async(const void* data, uint64_t bytes_size, bool force = false);		// if force is true, it will enqueu the message regardless of internal_buffer_size		

		rxcpp::observable<netcore::cnetmem_ptr> on_msg_received();

		~net_messenger_async();
	private:
		struct net_messenger_async_impl;
		spimpl::unique_impl_ptr<net_messenger_async_impl> _impl;		
	};	
}

