#pragma once
#include "net_messenger_async.h"
#include "interface/socket_async.h"
#include <memory>
#include <rx/rx.hpp>
#include <boost/asio.hpp>
namespace netutils
{
	struct net_messenger_async::net_messenger_async_impl
	{		
		enum read_state {
			READING_LENGTH_PREFIX,
			READING_MSG
		};

		std::shared_ptr<netcore::socket_async> _client_socket;		
		netcore::netmem_ptr _read_cache;
		netcore::netmem_ptr _read_msg;
		rxcpp::subjects::subject<netcore::cnetmem_ptr> _on_msg_received_subject;
		rxcpp::composite_subscription _on_data_received_sub;

		bool _enable_buffer_limit{ false };
		size_t _internal_buffer_size_limit{ 2 * 1024 * 1024 };	// 2MB internal buffer;

		read_state _current_read_state{ read_state::READING_LENGTH_PREFIX };
		size_t _current_msg_length_prefix{ 0 };

		net_messenger_async_impl(std::shared_ptr<netcore::socket_async> socket) :			
			_client_socket(socket), _read_cache(new netcore::netmem()), _read_msg(new netcore::netmem())
		{

		}
	};
}
