#pragma once
#include <rx/rx.hpp>
#include <boost/asio.hpp>
#include <chrono>
#include <memory>
#include <atomic>

namespace net
{
	namespace utils 
	{
		class periodic_timer final : public std::enable_shared_from_this<periodic_timer>
		{			
		public:
			using unit_t = void*;
			using interval = std::chrono::nanoseconds;
			using periodic_timer_ptr = std::shared_ptr<periodic_timer>;

			static std::shared_ptr<periodic_timer> create(boost::asio::io_context& ctx);

			bool is_started() const;

			void start_async();
			void stop_async();

			void set_timer_interval(interval interv);
			interval timer_interval() const;

			rxcpp::observable<unit_t> on_tick();

		private:

			periodic_timer(boost::asio::io_context& ctx);

			std::atomic<interval> _timer_interval{ interval(5) };
			boost::asio::io_context& _iocontext;
			boost::asio::io_context::strand _strand;
			std::atomic_bool _started{ false };
			rxcpp::subjects::subject<unit_t> _on_tick_subject;
			boost::asio::steady_timer _timer;

			void on_tick_handler(std::shared_ptr<periodic_timer>, const boost::system::error_code& e);
			void schedule_timer();
		};

	}
}
