#include "listener_bsock_async.h"
#include "listener_bsock_async_impl.h"
#include <boost/bind.hpp>
#include "client_bsock_async.h"

namespace netcore
{
#pragma region Factory Methods
	std::shared_ptr<listener_bsock_async> listener_bsock_async::create(boost::asio::io_context& iocontext)
	{
		// make shared cannot access the private constructors
		return std::shared_ptr<listener_bsock_async>(new listener_bsock_async(iocontext));
	}
#pragma endregion

#pragma region Constructors
	listener_bsock_async::listener_bsock_async(boost::asio::io_context& iocontext) : _impl(spimpl::make_unique_impl<listener_bsock_async_impl>(iocontext))
	{

	}
#pragma endregion

#pragma region Public Methods

	void listener_bsock_async::listen()
	{
		if (_impl->_is_listening)
			return;

		_impl->_is_listening = true;		
		_impl->_iocontext.post(boost::bind(&listener_bsock_async::accept_performer, this, shared_from_this()));
	}

	void listener_bsock_async::stop()
	{
		if (_impl->_is_listening) {
			_impl->_iocontext.post(boost::bind(&listener_bsock_async::stop_performer, this, shared_from_this()));
		}
	}

	bool listener_bsock_async::is_listening()
	{
		return _impl->_is_listening;
	}

	int listener_bsock_async::port()
	{
		return _impl->_port;
	}

	void listener_bsock_async::set_port(int port)
	{
		if (_impl->_is_listening)
			return;

		_impl->_port = port;
	}

#pragma endregion

#pragma region Events

	rxcpp::observable<std::shared_ptr<socket_async>> listener_bsock_async::on_client_connected()
	{
		return _impl->_on_client_connected_subject.get_observable().as_dynamic();
	}
#pragma endregion

#pragma region Performers

	// use this for thread safety only from inside iocontext. access to _acceptor must be thread safe
	void listener_bsock_async::accept_performer(std::shared_ptr<listener_bsock_async> pthis)
	{
		using boost_socket = boost::asio::ip::tcp::socket;
		if(!_impl->_acceptor.is_open()) {			
			_impl->_acceptor.open(boost::asio::ip::tcp::v4());
			boost::asio::ip::tcp::endpoint ep(boost::asio::ip::tcp::v4(), _impl->_port);			
			_impl->_acceptor.bind(ep);
			_impl->_acceptor.listen();
		}
		auto socket_handle = std::make_shared<boost_socket>(_impl->_iocontext);
		_impl->_acceptor.async_accept(*socket_handle, boost::bind(&listener_bsock_async::accept_handler, this, shared_from_this(),
			socket_handle, boost::asio::placeholders::error));
	}

	void listener_bsock_async::stop_performer(std::shared_ptr<listener_bsock_async> pthis)
	{
		_impl->_acceptor.cancel();
	}

#pragma endregion

#pragma region Handlers

	void listener_bsock_async::accept_handler(std::shared_ptr<listener_bsock_async> pthis,
		std::shared_ptr<boost::asio::ip::tcp::socket> socket_handle, const boost::system::error_code& error)
	{
		if (!error) {
			auto client_socket = client_bsock_async::create(_impl->_iocontext, socket_handle);
			accept_performer(pthis);			

			_impl->_on_client_connected_subject.get_subscriber().on_next(client_socket);
		}
		else {
			_impl->_acceptor.close();
			_impl->_is_listening = false;
		}
	}
#pragma endregion
}