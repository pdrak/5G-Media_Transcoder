#pragma once

#include "trans_net_mod.h"
#include "interface/socket_async.h"
#include "listener_bsock_async.h"
#include "net_messenger_async.h"
#include <boost/asio.hpp>
#include <rx/rx.hpp>
#include <unordered_set>
#include <unordered_map>

namespace trans_net
{
	struct trans_net_mod::trans_net_mod_impl
	{
		const int _default_config_port = 18092;
		const int _default_in_data_port = 18091;
		const int _default_out_data_port = 18090;

		boost::asio::io_context _iocontext;
		boost::asio::executor_work_guard<boost::asio::io_context::executor_type> wg = boost::asio::make_work_guard(_iocontext);
		std::shared_ptr<netcore::socket_async> _config_socket;
		std::shared_ptr<netcore::socket_async> _in_data_socket;
		std::unordered_set<std::shared_ptr<netcore::socket_async>> _out_data_sockets;

		std::shared_ptr<netcore::listener_bsock_async> _config_listener;
		std::shared_ptr<netcore::listener_bsock_async> _in_data_listener;
		std::shared_ptr<netcore::listener_bsock_async> _out_data_listener;

		std::shared_ptr<netutils::net_messenger_async> _in_data_net_msger;
		std::shared_ptr<netutils::net_messenger_async> _config_net_msger;
		std::unordered_map<std::shared_ptr<netcore::socket_async>, std::shared_ptr<netutils::net_messenger_async>> _out_data_net_msgers;
		std::unordered_map<std::shared_ptr<netcore::socket_async>, rxcpp::composite_subscription> _out_data_socket_subscriptions;

		rxcpp::subjects::subject<netcore::cnetmem_ptr> _on_config_received_subject;
		rxcpp::subjects::subject<netcore::cnetmem_ptr> _on_in_data_received_subject;

		rxcpp::composite_subscription _config_socket_subscriptions;
		rxcpp::composite_subscription _in_data_socket_subscriptions;
		//rxcpp::composite_subscription _out_data_socket_subscriptions;

		rxcpp::composite_subscription _config_listener_subscription;
		rxcpp::composite_subscription _in_data_listener_subscription;
		rxcpp::composite_subscription _out_data_listener_subscription;

		bool _enable_buffer_limit{ true };
		size_t _buffer_limit_size{ 500000000 }; // 500 MB

		bool _isactive{ false };

		trans_net_mod_impl() :
			_config_listener(netcore::listener_bsock_async::create(_iocontext)),
			_in_data_listener(netcore::listener_bsock_async::create(_iocontext)),
			_out_data_listener(netcore::listener_bsock_async::create(_iocontext))
		{

		}
		
		trans_net_mod_impl(int config_port, int in_data_port, int out_data_port) :
			_config_listener(netcore::listener_bsock_async::create(_iocontext)),
			_default_config_port(config_port),
			_in_data_listener(netcore::listener_bsock_async::create(_iocontext)),
			_default_in_data_port(in_data_port),
			_out_data_listener(netcore::listener_bsock_async::create(_iocontext)),
			_default_out_data_port(out_data_port)
		{

		}
	};
}
