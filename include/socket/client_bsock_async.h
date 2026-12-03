#pragma once
#include <memory>
#include "interface/socket_async.h"
#include "spimpl.h"
#include <boost/asio.hpp>
#include <string>

namespace netcore
{
	class client_bsock_async final : public std::enable_shared_from_this<client_bsock_async>, public socket_async
	{
	private:
		client_bsock_async(boost::asio::io_context& iocontext);
		client_bsock_async(boost::asio::io_context& iocontext, std::shared_ptr<boost::asio::ip::tcp::socket> socket);

	public:
		~client_bsock_async();

		client_bsock_async(const client_bsock_async& other) = delete;
		client_bsock_async(client_bsock_async&& other) = delete;
		client_bsock_async& operator=(const client_bsock_async& other) = delete;

		static std::shared_ptr<client_bsock_async> create(boost::asio::io_context& iocontext);
		static std::shared_ptr<client_bsock_async> create(boost::asio::io_context& iocontext, std::shared_ptr<boost::asio::ip::tcp::socket> socket);

		virtual void connect(const std::string connection_string) override;
		virtual void disconnect() override;

		virtual bool is_connected() override;

		virtual size_t internal_buffer_size_in_bytes() override;
		virtual void send_data_async(const void* data, size_t byte_size) override;				

		virtual rxcpp::observable<unit_t> on_connected() override;
		virtual rxcpp::observable<unit_t> on_disconnected() override;
		virtual rxcpp::observable<unit_t> on_connection_failed() override;
		virtual rxcpp::observable<const cnetmem_ptr> on_received_data() override;

	private:

		struct client_bsock_async_impl;
		spimpl::unique_impl_ptr<client_bsock_async_impl> _impl;
		
		void socket_disconnect();

		// called from factory methods because shared_from_this is not valid inside constructor
		void init();

		void write_poster(const std::shared_ptr<client_bsock_async> pthis, cnetmem_ptr data);
		void initialziation_performer(const std::shared_ptr<client_bsock_async> pthis);
		void connection_performer(const std::shared_ptr<client_bsock_async> pthis, boost::asio::ip::tcp::endpoint ep);
		void read_performer(const std::shared_ptr<client_bsock_async> pthis);

		void disconnection_handler(const std::shared_ptr<client_bsock_async> pthis);
		void connection_handler(const std::shared_ptr<client_bsock_async> pthis, const boost::system::error_code& error);
		void read_handler(const std::shared_ptr<client_bsock_async> pthis, const boost::system::error_code& error, std::size_t bytes_transferred);
		void write_handler(const std::shared_ptr<client_bsock_async> pthis, int write_count, const boost::system::error_code& error, std::size_t bytes_transferred);
	};
}