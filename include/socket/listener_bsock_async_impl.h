#pragma once
#include "listener_bsock_async.h"
#include <boost/asio.hpp>
#include <rx/rx.hpp>

namespace netcore
{
	struct listener_bsock_async::listener_bsock_async_impl
	{
		using boost_tcp = boost::asio::ip::tcp;

		boost::asio::io_context& _iocontext;
		boost::asio::ip::tcp::acceptor _acceptor;
		int _port { 8080 };
		bool _is_listening{ false };
		rxcpp::subjects::subject<std::shared_ptr<socket_async>> _on_client_connected_subject;

		listener_bsock_async_impl(boost::asio::io_context& iocontext) : _iocontext(iocontext), _acceptor(iocontext)
		{

		}
	};
}