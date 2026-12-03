#include "trans_net_mod.h"
#include "trans_net_mod_impl.h"

namespace trans_net
{
#pragma region Public methods

	trans_net_mod::trans_net_mod() : _impl(spimpl::make_unique_impl<trans_net_mod_impl>())
	{
		_impl->_config_listener->set_port(_impl->_default_config_port);
		_impl->_in_data_listener->set_port(_impl->_default_in_data_port);
		_impl->_out_data_listener->set_port(_impl->_default_out_data_port);

		_impl->_config_listener_subscription = _impl->_config_listener->on_client_connected().subscribe([this](auto socket) {
			this->config_client_connected_handler(socket);
		});

		_impl->_in_data_listener_subscription = _impl->_in_data_listener->on_client_connected().subscribe([this](auto socket) {
			this->in_data_client_connected_handler(socket);
		});

		_impl->_out_data_listener_subscription = _impl->_out_data_listener->on_client_connected().subscribe([this](auto socket) {
			this->out_data_client_connected_handler(socket);
		});
	}
	
	trans_net_mod::trans_net_mod(int config_port, int in_data_port, int out_data_port) : _impl(spimpl::make_unique_impl<trans_net_mod_impl>(config_port, in_data_port, out_data_port))
	{
		_impl->_config_listener->set_port(_impl->_default_config_port);
		_impl->_in_data_listener->set_port(_impl->_default_in_data_port);
		_impl->_out_data_listener->set_port(_impl->_default_out_data_port);

		_impl->_config_listener_subscription = _impl->_config_listener->on_client_connected().subscribe([this](auto socket) {
			this->config_client_connected_handler(socket);
		});

		_impl->_in_data_listener_subscription = _impl->_in_data_listener->on_client_connected().subscribe([this](auto socket) {
			this->in_data_client_connected_handler(socket);
		});

		_impl->_out_data_listener_subscription = _impl->_out_data_listener->on_client_connected().subscribe([this](auto socket) {
			this->out_data_client_connected_handler(socket);
		});
	}

    trans_net_mod::~trans_net_mod()
    {
        stop_async();
    }

	int trans_net_mod::config_port() const
	{
		return _impl->_config_listener->port();
	}
	void trans_net_mod::set_config_port(int val)
	{
		_impl->_config_listener->set_port(val);
	}
	int trans_net_mod::in_data_port() const
	{
		return _impl->_in_data_listener->port();
	}
	void trans_net_mod::set_in_data_port(int val)
	{
		_impl->_in_data_listener->set_port(val);
	}

	int trans_net_mod::out_data_port() const
	{
		return _impl->_out_data_listener->port();
	}
	void trans_net_mod::set_out_data_port(int val)
	{
		_impl->_out_data_listener->set_port(val);
	}

	void trans_net_mod::start_async()
	{
		if (_impl->_isactive)
			return;

		_impl->_config_listener->listen();
		_impl->_in_data_listener->listen();
		_impl->_out_data_listener->listen();

		_impl->_isactive = true;
	}
	void trans_net_mod::stop_async()
	{
		if (!_impl->_isactive)
			return;

		unsubscribe_config_socket_events();
		unsubscribe_in_data_socket_events();

		if (_impl->_config_socket != nullptr)
			_impl->_config_socket->disconnect();
		if (_impl->_in_data_socket != nullptr)
			_impl->_in_data_socket->disconnect();

		for (auto s : _impl->_out_data_sockets)
			s->disconnect();

		_impl->_config_net_msger.reset();
		_impl->_in_data_net_msger.reset();
		_impl->_out_data_net_msgers.clear();

		_impl->_config_socket.reset();
		_impl->_in_data_socket.reset();
		_impl->_out_data_sockets.clear();

		_impl->_config_listener->stop();
		_impl->_in_data_listener->stop();
		_impl->_out_data_listener->stop();

		_impl->_isactive = false;
	}
	void trans_net_mod::process()
	{
		_impl->_iocontext.poll();
	}
	void trans_net_mod::run()
	{
		_impl->_iocontext.run();
	}
	
	void trans_net_mod::set_enable_buffer_limit(bool val)
	{
		_impl->_enable_buffer_limit = val;
	}
	void trans_net_mod::set_buffer_size_limit(size_t byte_size)
	{
		_impl->_buffer_limit_size = byte_size;
	}
	void trans_net_mod::send_data_async(netcore::cnetmem_ptr data)
	{
		if (_impl->_isactive) {
			for(auto msger : _impl->_out_data_net_msgers)
				msger.second->send_data_async(data->data(), data->size(), false);
		}
	}
	rxcpp::observable<netcore::cnetmem_ptr> trans_net_mod::on_config_received()
	{
		return _impl->_on_config_received_subject.get_observable();
	}
	rxcpp::observable<netcore::cnetmem_ptr> trans_net_mod::on_data_received()
	{
		return _impl->_on_in_data_received_subject.get_observable();
	}

#pragma endregion

#pragma region Private methods
	void trans_net_mod::config_client_connected_handler(std::shared_ptr<netcore::socket_async> socket)
	{
		if (_impl->_config_socket == nullptr) {
			_impl->_config_socket = socket;
			_impl->_config_net_msger = netutils::net_messenger_async::create(socket);
			subscribe_config_socket_events();
		}
		else
			socket->disconnect();
	}
	void trans_net_mod::in_data_client_connected_handler(std::shared_ptr<netcore::socket_async> socket)
	{
		if (_impl->_in_data_socket == nullptr) {
			_impl->_in_data_socket = socket;
			_impl->_in_data_net_msger = netutils::net_messenger_async::create(socket);
			setup_data_msger(_impl->_in_data_net_msger);
			subscribe_in_data_socket_events();
			//_impl->_in_data_listener->stop();	// only accept one connection for input data
		}
		else
			socket->disconnect();
	}

	void trans_net_mod::out_data_client_connected_handler(std::shared_ptr<netcore::socket_async> socket)
	{
		auto msger = netutils::net_messenger_async::create(socket);
		setup_data_msger(msger);
		auto sub = subscribe_out_data_socket_events(socket, msger);

		_impl->_out_data_sockets.insert(socket);
		_impl->_out_data_net_msgers.insert(std::make_pair(socket, msger));
		_impl->_out_data_socket_subscriptions.insert(std::make_pair(socket, sub));
	}

	void trans_net_mod::subscribe_config_socket_events()
	{
		if (_impl->_config_socket != nullptr) {
			rxcpp::composite_subscription sub;

			sub.add( _impl->_config_socket->on_disconnected().subscribe([this](auto _) {
				this->unsubscribe_config_socket_events();
				_impl->_config_net_msger.reset();
				_impl->_config_socket.reset();
			}));
			sub.add(_impl->_config_net_msger->on_msg_received().subscribe([this](auto data) {
				_impl->_on_config_received_subject.get_subscriber().on_next(data);
			}));

			_impl->_config_socket_subscriptions = sub;
		}
	}
	void trans_net_mod::unsubscribe_config_socket_events()
	{
		_impl->_config_socket_subscriptions.unsubscribe();
		_impl->_config_socket_subscriptions.clear();
	}
	void trans_net_mod::subscribe_in_data_socket_events()
	{
		if (_impl->_in_data_socket != nullptr) {
			rxcpp::composite_subscription sub;

			sub.add(_impl->_in_data_socket->on_disconnected().subscribe([this](auto _) {
				this->unsubscribe_in_data_socket_events();
				_impl->_in_data_net_msger.reset();
				_impl->_in_data_socket.reset();
				//if (_impl->_isactive)
				//	_impl->_in_data_listener->listen();
			}));
			sub.add(_impl->_in_data_net_msger->on_msg_received().subscribe([this](auto data) {
				_impl->_on_in_data_received_subject.get_subscriber().on_next(data);
			}));
			_impl->_in_data_socket_subscriptions = sub;
		}
	}

	void trans_net_mod::unsubscribe_in_data_socket_events()
	{
		_impl->_in_data_socket_subscriptions.unsubscribe();
		_impl->_in_data_socket_subscriptions.clear();
	}

	rxcpp::composite_subscription trans_net_mod::subscribe_out_data_socket_events(std::shared_ptr<netcore::socket_async> socket, std::shared_ptr<netutils::net_messenger_async> msger)
	{
		rxcpp::composite_subscription sub;
		sub.add(socket->on_disconnected().subscribe([this, socket](auto _) {
			this->unsubscribe_out_data_socket_events(_impl->_out_data_socket_subscriptions[socket]);
			_impl->_out_data_net_msgers.erase(socket);
			_impl->_out_data_socket_subscriptions.erase(socket);
			_impl->_out_data_sockets.erase(socket);
		}));
		return sub;
	}

	void trans_net_mod::unsubscribe_out_data_socket_events(rxcpp::composite_subscription& sub)
	{
		sub.unsubscribe();
		sub.clear();
	}

	void trans_net_mod::setup_data_msger(std::shared_ptr<netutils::net_messenger_async> msger)
	{
		msger->set_enable_buffer_limit(_impl->_enable_buffer_limit);
		msger->set_internal_buffer_size_limit(_impl->_buffer_limit_size);
	}

#pragma endregion
}
