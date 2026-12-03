#pragma once
#include "rxdefs.h"
#include <rx/rx.hpp>
namespace netcore
{
	class socket_async;

	class listener
	{
	protected:
		listener() { };
	public:
		
		
		listener(const listener& other) = delete;
		listener(listener&& other) = delete;
		listener& operator=(const listener& other) = delete;

		virtual int port() = 0;
		virtual void set_port(int port) = 0;

		virtual void listen() = 0;
		virtual void stop() = 0;
		virtual bool is_listening() = 0;
		virtual rxcpp::observable<std::shared_ptr<socket_async>> on_client_connected() = 0;

		virtual ~listener() { };
	};
}