#pragma once
#include <memory>
#include <boost/asio.hpp>
#include <boost/asio/strand.hpp>
#include <rx/rx.hpp>
#include "interface/netmem.h"

namespace netcore
{
	struct client_bsock_async::client_bsock_async_impl
	{
#pragma region Constants
		static const int read_buffer_size = 1000000;
#pragma endregion

#pragma region connection_status enum
		enum class connection_status
		{
			CONNECTING,
			CONNECTED,
			DISCONNECTING,
			DISCONNECTED
		};
#pragma endregion

		boost::asio::io_context& _iocontext;
		std::shared_ptr<boost::asio::ip::tcp::socket> _socket;
		boost::asio::io_context::strand _strand;

		std::deque<cnetmem_ptr>_write_buffers;		
		netmem_ptr _in_buffer;

		connection_status _connection_status{ connection_status::DISCONNECTED };

		bool _pending_read { false };
		bool _pending_write { false };

		uint64_t _internal_buffer_size_in_bytes{ 0 };

#pragma region Subjects

		rxcpp::subjects::subject<unit_t> _on_connected_subject;
		rxcpp::subjects::subject<unit_t> _on_disconnected_subject;
		rxcpp::subjects::subject<unit_t> _on_connection_failed_subject;
		rxcpp::subjects::subject<const cnetmem_ptr> _on_received_data_subject;

#pragma endregion

#pragma region Constructors
		client_bsock_async_impl(boost::asio::io_context& iocontext) :
			_iocontext(iocontext),
			_socket(std::make_shared<boost::asio::ip::tcp::socket>(iocontext)),
			_strand(iocontext),			
			_in_buffer(std::make_shared<netmem>(1000000)) // 1000000 instead of read_buffer_size. strange compilation error in other projects using bsock_async library ! DRAK
		{

		}

		client_bsock_async_impl(boost::asio::io_context& iocontext,
								const std::shared_ptr<boost::asio::ip::tcp::socket> socket) :
			_iocontext(iocontext),
			_socket(socket),
			_strand(iocontext),			
			_in_buffer(std::make_shared<netmem>(1000000)) // 1000000 instead of read_buffer_size. strange compilation error in other projects using bsock_async library ! DRAK
		{

		}
#pragma endregion
	};
}