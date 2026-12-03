#pragma once

#include "socket/spimpl.h"
#include "socket/interface/netmem.h"
#include "socket/interface/socket_async.h"
#include "socket/net_messenger_async.h"
#include "rx/rx.hpp"

namespace trans_net
{
	class trans_net_mod
	{
	public:
		trans_net_mod();
		trans_net_mod(int config_port, int in_data_port, int out_data_port);

		trans_net_mod(const trans_net_mod& other) = delete;
		trans_net_mod(trans_net_mod&& other) = delete;
		trans_net_mod& operator=(const trans_net_mod& other) = delete;

		int config_port() const;
		void set_config_port(int val);

		int in_data_port() const;
		void set_in_data_port(int val);

		int out_data_port() const;
		void set_out_data_port(int val);

		void start_async();
		void stop_async();

		void process(); // non-blocking
		void run(); // blocking

		void set_enable_buffer_limit(bool val);
		void set_buffer_size_limit(size_t byte_size);

		void send_data_async(netcore::cnetmem_ptr data);

		rxcpp::observable<netcore::cnetmem_ptr> on_config_received();
		rxcpp::observable<netcore::cnetmem_ptr> on_data_received();

		~trans_net_mod();

	private:
		struct trans_net_mod_impl;
		spimpl::unique_impl_ptr<trans_net_mod_impl> _impl;

		void setup_data_msger(std::shared_ptr<netutils::net_messenger_async> msger);

		void config_client_connected_handler(std::shared_ptr<netcore::socket_async> socket);
		void in_data_client_connected_handler(std::shared_ptr<netcore::socket_async> socket);
		void out_data_client_connected_handler(std::shared_ptr<netcore::socket_async> socket);

		void subscribe_config_socket_events();
		void unsubscribe_config_socket_events();

		void subscribe_in_data_socket_events();
		void unsubscribe_in_data_socket_events();

		rxcpp::composite_subscription subscribe_out_data_socket_events(std::shared_ptr<netcore::socket_async> socket, std::shared_ptr<netutils::net_messenger_async> msger);
		void unsubscribe_out_data_socket_events(rxcpp::composite_subscription& sub);

	};
}
