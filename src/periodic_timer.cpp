#include "periodic_timer.h"
#include <boost/bind.hpp>

namespace net
{
	namespace utils
	{
#pragma region Constructor
		periodic_timer::periodic_timer(boost::asio::io_context & ctx) :
			_iocontext(ctx), _strand(ctx), _timer(ctx)
		{

		}

		std::shared_ptr<periodic_timer> periodic_timer::create(boost::asio::io_context& ctx)
		{
			return std::shared_ptr<periodic_timer>(new periodic_timer(ctx));
		}
#pragma endregion

#pragma region Public Methods

		bool periodic_timer::is_started() const
		{
			return _started;
		}

		void periodic_timer::start_async()
		{
			_strand.post([pthis = shared_from_this()]() {
				if (!pthis->_started) {
					pthis->schedule_timer();
				}
			});
		}
		void periodic_timer::stop_async()
		{
			_strand.post([pthis = shared_from_this()]{
				if (pthis->_started) {
					pthis->_timer.cancel();
				}
			});
		}
		void periodic_timer::set_timer_interval(interval interv)
		{
			if(_started) {
				_strand.post([pthis = shared_from_this(), interv]{
					pthis->_timer_interval = interv;
				});
			}
			else {
				_timer_interval = interv;
			}
		}

		periodic_timer::interval periodic_timer::timer_interval() const
		{
			return _timer_interval;
		}
		rxcpp::observable<periodic_timer::unit_t> periodic_timer::on_tick()
		{
			return _on_tick_subject.get_observable();
		}

#pragma endregion

#pragma Private Methods
		void periodic_timer::on_tick_handler(std::shared_ptr<periodic_timer> pthis, const boost::system::error_code& e)
		{
			if (!e) {
				_on_tick_subject.get_subscriber().on_next(nullptr);
				schedule_timer();
			}
			else {
				_started = false;
			}
		}

		void periodic_timer::schedule_timer()
		{
			periodic_timer::interval tinterval = _timer_interval;		// from atomic to non-atomic value
			_timer.expires_after(tinterval);
			_started = true;
			_timer.async_wait(boost::bind(&periodic_timer::on_tick_handler, this, shared_from_this(), boost::asio::placeholders::error));
		}
#pragma endregion
	}
}