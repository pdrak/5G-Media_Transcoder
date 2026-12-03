#pragma once

// forward declaration of io service & error code
namespace boost
{
	namespace asio
	{
		class io_context;

		namespace ip 
		{			
			class tcp;
		}
	}

	namespace system
	{
		class error_code;
	}
}

