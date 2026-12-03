#pragma once
#include <memory>
#include "interface/listener.h"
#include "boost/asio.hpp"
#include "spimpl.h"
namespace netcore
{
	class listener_bsock_async final : public std::enable_shared_from_this<listener_bsock_async>, public listener
	{
	private:
		listener_bsock_async(boost::asio::io_context& iocontext);
	public:
		static std::shared_ptr<listener_bsock_async> create(boost::asio::io_context& iocontext);

		virtual int port() override;
		virtual void set_port(int port) override;

		virtual void listen() override;
		virtual void stop() override;
		virtual bool is_listening() override;		
		virtual rxcpp::observable<std::shared_ptr<socket_async>> on_client_connected() override;

	private:

		struct listener_bsock_async_impl;
		spimpl::unique_impl_ptr<listener_bsock_async_impl> _impl;
		
		void accept_performer(std::shared_ptr<listener_bsock_async> pthis);
		void stop_performer(std::shared_ptr<listener_bsock_async> pthis);
		void accept_handler(std::shared_ptr<listener_bsock_async> pthis, std::shared_ptr<boost::asio::ip::tcp::socket> socket_handle, const boost::system::error_code& error);
	};
}