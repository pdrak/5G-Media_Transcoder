#include "client_bsock_async.h"
#include "client_bsock_async_impl.h"
#include <boost/bind.hpp>
#include <memory>
#include <string>
#include <boost/asio.hpp>

using boost::asio::ip::tcp;

namespace netcore
{
	
#pragma region Factory Methods
	/// factory methods
	std::shared_ptr<client_bsock_async> client_bsock_async::create(boost::asio::io_context& iocontext)
	{
		//return std::make_shared<client_bsock_async>(iocontext);
		// make shared cannot access the private constructors

		auto client_sock = std::shared_ptr<client_bsock_async>(new client_bsock_async(iocontext));
		client_sock->init();
		return client_sock;
	}
	
	std::shared_ptr<client_bsock_async> client_bsock_async::create(boost::asio::io_context& iocontext, std::shared_ptr<boost::asio::ip::tcp::socket> socket)
	{
		//return std::make_shared<client_bsock_async>(iocontext, socket);
		// make shared cannot access the private constructors

		auto client_sock = std::shared_ptr<client_bsock_async>(new client_bsock_async(iocontext,socket));
		client_sock->init();
		return client_sock;
	}
#pragma endregion

#pragma region Constructors
	client_bsock_async::client_bsock_async(boost::asio::io_context& iocontext) :
		_impl(spimpl::make_unique_impl<client_bsock_async_impl>(iocontext))
	{

	}
	client_bsock_async::client_bsock_async(boost::asio::io_context& iocontext, const std::shared_ptr<boost::asio::ip::tcp::socket> socket) : 
		_impl(spimpl::make_unique_impl<client_bsock_async_impl>(iocontext,socket))
	{
		// shared from this is not valid inside constructor
		// moved initialization code to factory method		
	}

#pragma endregion

	client_bsock_async::~client_bsock_async()
	{
		//std::cout << "socket destructor" << std::endl;
	}

#pragma region Initialization

	void client_bsock_async::init()
	{
		_impl->_strand.post(boost::bind(&client_bsock_async::initialziation_performer, this, shared_from_this()));
	}

#pragma endregion

#pragma region Socket Interface

	bool client_bsock_async::is_connected()
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;
		return _impl->_connection_status == connection_status::CONNECTED;
	}

	uint64_t client_bsock_async::internal_buffer_size_in_bytes()
	{
		return _impl->_internal_buffer_size_in_bytes;
	}

	void client_bsock_async::connect(const std::string connection_string)
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;

		if (_impl->_connection_status != connection_status::DISCONNECTED)
			return;

		auto port_delimiter_index = connection_string.find_first_of(':');
		std::string host = connection_string.substr(0, port_delimiter_index);
		std::string port = connection_string.substr(port_delimiter_index + 1);

		tcp::resolver resolver(_impl->_iocontext);
		tcp::resolver::query query(host, port);
		tcp::resolver::iterator endpoint = resolver.resolve(query);		

		_impl->_strand.post(boost::bind(&client_bsock_async::connection_performer, this, shared_from_this(), *endpoint));

	}
	
	void client_bsock_async::disconnect()
	{
		_impl->_iocontext.post(boost::bind(&client_bsock_async::disconnection_handler, this, shared_from_this()));
	}
	
	void client_bsock_async::send_data_async(const void* data, uint64_t byte_size)
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;
		if (_impl->_connection_status != connection_status::CONNECTED)
			return;

		// create copy of the data
		auto datacopy = std::make_shared<netmem>(byte_size);
		auto pData = reinterpret_cast<const char*>(data);
		std::copy(pData, pData + byte_size, datacopy->data());

		// call poster (thread safe way to access _write_buffers)
		_impl->_strand.post(boost::bind(&client_bsock_async::write_poster, this, shared_from_this(), datacopy));
	}

#pragma endregion

#pragma region Posters
	// use this for thread safety. the access to _write_buffers is thread safe. this should be run in iocontext
	void client_bsock_async::write_poster(const std::shared_ptr<client_bsock_async> pthis, cnetmem_ptr data)
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;
		if (_impl->_connection_status != connection_status::CONNECTED)
			return;

		_impl->_internal_buffer_size_in_bytes += data->size();
		_impl->_write_buffers.push_back(data);

		if (!_impl->_pending_write) {
			_impl->_pending_write = true;

			// initiate a write handler. do the actual sending from the iocontext
			_impl->_strand.post(boost::bind(&client_bsock_async::write_handler, this, shared_from_this(), 0, boost::system::error_code(), 0));
		}
	}
#pragma endregion

#pragma region Performers
	// use this for thread safety. access to socket is thread safe. run from inside iocontext
	void client_bsock_async::read_performer(const std::shared_ptr<client_bsock_async> pthis)
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;
		if (_impl->_connection_status != connection_status::CONNECTED)
			return;

		if (_impl->_pending_read)
			return;

		// initiate read operation on socket
		_impl->_pending_read = true;
		_impl->_in_buffer->resize(client_bsock_async_impl::read_buffer_size);
		_impl->_socket->async_read_some(boost::asio::buffer(*_impl->_in_buffer),
			_impl->_strand.wrap(
				boost::bind(&client_bsock_async::read_handler, this, shared_from_this(), boost::asio::placeholders::error, boost::asio::placeholders::bytes_transferred)
			));
	}

	// use this for thread safety. access to socket is thread safe. run from inside iocontext
	void client_bsock_async::connection_performer(const std::shared_ptr<client_bsock_async> pthis, boost::asio::ip::tcp::endpoint ep)
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;
		if (_impl->_connection_status != connection_status::DISCONNECTED)
			return;

		_impl->_connection_status = connection_status::CONNECTING;

		boost::asio::ip::tcp::no_delay nodelay_option(true);
		_impl->_socket->open(boost::asio::ip::tcp::v4());
		_impl->_socket->set_option(nodelay_option);

		_impl->_socket->async_connect(ep,
			_impl->_strand.wrap(
				boost::bind(&client_bsock_async::connection_handler, this,
					shared_from_this(),
					boost::asio::placeholders::error)));
	}

	void client_bsock_async::initialziation_performer(const std::shared_ptr<client_bsock_async> pthis)
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;
		// TODO: set connection status based on the socket's state ???
		if (_impl->_socket->is_open())
		{
			_impl->_connection_status = connection_status::CONNECTING;
			// queue the connection handler to be run
			_impl->_strand.post(boost::bind(&client_bsock_async::connection_handler, this, shared_from_this(),
				boost::system::error_code()));
		}
	}

#pragma endregion

#pragma region Disconnect

	void client_bsock_async::socket_disconnect()
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;

		if (_impl->_connection_status == connection_status::DISCONNECTED)
			return;

		bool is_failed_connection_attempt = _impl->_connection_status == connection_status::CONNECTING;

		if (_impl->_connection_status != connection_status::DISCONNECTING)		// socket close not issued yet
		{
			try {
				//_impl->_socket->cancel();
				_impl->_socket->shutdown(boost::asio::ip::tcp::socket::shutdown_both);
			}
			catch (boost::exception& ex)
			{
				// silent exception handling
			}
			_impl->_socket->close();
			_impl->_connection_status = connection_status::DISCONNECTING;
		}

		if (_impl->_connection_status == connection_status::DISCONNECTING)
		{
			// if not any pending reads or writes raise disconnection event
			if (!_impl->_pending_read && !_impl->_pending_write)
			{				
				_impl->_internal_buffer_size_in_bytes = 0;
				_impl->_connection_status = connection_status::DISCONNECTED;

				if (is_failed_connection_attempt)
					_impl->_on_connection_failed_subject.get_subscriber().on_next(unit_t(nullptr));
				else
					_impl->_on_disconnected_subject.get_subscriber().on_next(unit_t(nullptr));
			}
		}
	}
#pragma endregion

#pragma region Handlers
	void client_bsock_async::connection_handler(const std::shared_ptr<client_bsock_async> pthis, const boost::system::error_code& error)
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;
		if (error || _impl->_connection_status == connection_status::DISCONNECTING) {			
			socket_disconnect();
			return;
		}		
		_impl->_connection_status = connection_status::CONNECTED;
		// raise event
		_impl->_on_connected_subject.get_subscriber().on_next(unit_t(nullptr));
		// initiate read operation
		read_performer(pthis);
	}

	void client_bsock_async::disconnection_handler(const std::shared_ptr<client_bsock_async> pthis)
	{
		socket_disconnect();
	}

	void client_bsock_async::read_handler(const std::shared_ptr<client_bsock_async> pthis, const boost::system::error_code& error, std::size_t bytes_transferred)
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;
		_impl->_pending_read = false;

		if (error || _impl->_connection_status == connection_status::DISCONNECTING)
		{						
			socket_disconnect();
			return;
		}		
		// resize to bytes_transfered before raising the event
		_impl->_in_buffer->resize(bytes_transferred);
		// raise event
		_impl->_on_received_data_subject.get_subscriber().on_next(_impl->_in_buffer);
		// perform read
		read_performer(pthis);
	}
	void client_bsock_async::write_handler(const std::shared_ptr<client_bsock_async> pthis, int write_count, const boost::system::error_code& error, std::size_t bytes_transferred)
	{
		using connection_status = client_bsock_async::client_bsock_async_impl::connection_status;
		_impl->_pending_write = false;

		if (error || _impl->_connection_status == connection_status::DISCONNECTING)
		{
			_impl->_write_buffers.clear();
			_impl->_internal_buffer_size_in_bytes = 0;
			socket_disconnect();
			return;
		}

		for (auto i = 0; i < write_count; i++) {
			_impl->_internal_buffer_size_in_bytes -= _impl->_write_buffers[0]->size();
			_impl->_write_buffers.pop_front();
		}
		if (!_impl->_write_buffers.empty()) {
			_impl->_pending_write = true;

			auto write_buffer_count = _impl->_write_buffers.size();

			std::vector<boost::asio::const_buffer> bufs;
			for (auto i = 0; i < write_buffer_count; i++)
				bufs.push_back(boost::asio::buffer(*_impl->_write_buffers[i]));

			// use async write instead of write_some to trigger the handler when the whole buffer has been written to the socket			
			// CANNOT ISSUE WRITE OPERATIONS WHILE A ASYNC WRITE IS PENDING (see boost doc)
			boost::asio::async_write(*_impl->_socket, bufs,
				_impl->_strand.wrap(
					boost::bind(&client_bsock_async::write_handler, this, shared_from_this(), write_buffer_count, boost::asio::placeholders::error, boost::asio::placeholders::bytes_transferred))
			);
		}
	}
#pragma endregion

#pragma region Events
	rxcpp::observable<unit_t> client_bsock_async::on_connected()
	{
		return _impl->_on_connected_subject.get_observable().as_dynamic();
	}

	rxcpp::observable<unit_t> client_bsock_async::on_disconnected()
	{
		return _impl->_on_disconnected_subject.get_observable().as_dynamic();
	}

	rxcpp::observable<unit_t> client_bsock_async::on_connection_failed()
	{
		return _impl->_on_connection_failed_subject.get_observable().as_dynamic();
	}

	rxcpp::observable<const cnetmem_ptr> client_bsock_async::on_received_data()
	{
		return _impl->_on_received_data_subject.get_observable().as_dynamic();
	}
#pragma endregion
}