#include "net_messenger_async.h"
#include "net_messenger_async_impl.h"
#include <memory>
#include <boost/bind.hpp>
#include <cassert>

using namespace netcore;

namespace netutils
{
	std::shared_ptr<net_messenger_async> net_messenger_async::create(std::shared_ptr<netcore::socket_async> client_socket)
	{
		return std::shared_ptr<net_messenger_async>(new net_messenger_async(client_socket));
	}

	net_messenger_async::net_messenger_async(std::shared_ptr<netcore::socket_async> client_socket)
		:_impl(spimpl::make_unique_impl<net_messenger_async_impl>(client_socket))
	{
		_impl->_on_data_received_sub = _impl->_client_socket->on_received_data().subscribe([this](cnetmem_ptr data) {

			using read_state = net_messenger_async_impl::read_state;			

			int current_data_pos = 0;

			bool done = false;
			while (!done) {
				int current_cache_length = _impl->_read_cache->size();
				switch (_impl->_current_read_state)
				{
				case read_state::READING_LENGTH_PREFIX:
					assert(current_cache_length < sizeof(uint64_t));
					//_impl->_current_msg_length_prefix = 0;
					if ((data->size() - current_data_pos + current_cache_length) >= sizeof(uint64_t)) {
						char* pMsgLegthPrefix = reinterpret_cast<char*>(&_impl->_current_msg_length_prefix);
						std::copy(_impl->_read_cache->begin(), _impl->_read_cache->begin() + current_cache_length, pMsgLegthPrefix);
						int remaining = sizeof(uint64_t) - current_cache_length;
						std::copy(data->begin() + current_data_pos, data->begin() + current_data_pos + remaining, pMsgLegthPrefix + current_cache_length);
						current_data_pos += remaining;
						_impl->_read_cache->clear();
						_impl->_current_read_state = read_state::READING_MSG;
						done = !(data->size() - current_data_pos > 0);
					}
					else {
						_impl->_current_msg_length_prefix = 0;
						for (; current_data_pos < data->size(); ++current_data_pos)
							_impl->_read_cache->push_back((*data)[current_data_pos]);
						done = true;
					}
					break;
				case read_state::READING_MSG:
					bool has_full_msg = data->size() - current_data_pos + _impl->_read_cache->size() >= _impl->_current_msg_length_prefix;
					if (has_full_msg) {
						//assert(_impl->_read_cache->size() <= _impl->_current_msg_length_prefix);
						_impl->_read_msg->resize(_impl->_current_msg_length_prefix);
						std::copy(_impl->_read_cache->begin(), _impl->_read_cache->begin() + current_cache_length, _impl->_read_msg->begin());
						int remaining = _impl->_current_msg_length_prefix - current_cache_length;
						std::copy(data->begin() + current_data_pos, data->begin() + current_data_pos + remaining, _impl->_read_msg->begin() + current_cache_length);
						current_data_pos += remaining;
						_impl->_on_msg_received_subject.get_subscriber().on_next(_impl->_read_msg);
						_impl->_read_cache->clear();
						_impl->_current_read_state = read_state::READING_LENGTH_PREFIX;
					}
					else {
						_impl->_read_cache->resize(current_cache_length + data->size() - current_data_pos);
						std::copy(data->begin() + current_data_pos, data->end(), _impl->_read_cache->begin() + current_cache_length);
						done = true;
					}
					break;
				}
			}
		});
	}

	void net_messenger_async::set_enable_buffer_limit(bool val)
	{
		_impl->_enable_buffer_limit = val;
	}

	bool net_messenger_async::is_buffer_limit_enabled() const
	{
		return _impl->_enable_buffer_limit;
	}

	void net_messenger_async::set_internal_buffer_size_limit(uint64_t size_in_bytes)
	{
		_impl->_internal_buffer_size_limit = size_in_bytes;
	}

	uint64_t net_messenger_async::get_internal_buffer_size_limit() const
	{
		return _impl->_internal_buffer_size_limit;
	}

	void net_messenger_async::send_data_async(const void* data, uint64_t bytes_size, bool force)
	{
		if(force || !_impl->_enable_buffer_limit || ((_impl->_client_socket->internal_buffer_size_in_bytes() + sizeof(uint64_t)+bytes_size) <= _impl->_internal_buffer_size_limit)) {
			// do length prefix
			_impl->_client_socket->send_data_async(&bytes_size, sizeof(bytes_size));
			// write content
			_impl->_client_socket->send_data_async(data, bytes_size);
		}
	}

	rxcpp::observable<netcore::cnetmem_ptr> net_messenger_async::on_msg_received()
	{
		return _impl->_on_msg_received_subject.get_observable().as_dynamic();
	}

	net_messenger_async::~net_messenger_async()
	{
		// free event handler
		_impl->_on_data_received_sub.unsubscribe();
	}
}