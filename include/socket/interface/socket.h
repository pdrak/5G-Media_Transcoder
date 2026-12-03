#pragma once

#include "socket/interface/netmem.h"
#include "socket/interface/rxdefs.h"
#include "rx/rx.hpp"

namespace netcore
{
	class socket
	{
	protected:
		socket() { };
	public:

		socket(const socket& other) = delete;
		socket(socket&& other) = delete;
		socket& operator=(const socket& other) = delete;

		virtual void connect(const std::string connection_string) = 0;
		virtual void disconnect() = 0;
		virtual bool is_connected() = 0;

		virtual ~socket() { };
	};
}