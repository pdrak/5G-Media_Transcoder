/**
	ChronoTimer.h

	Wrapper for the std::chrono

	@author Petros Drakoulis
*/

#pragma once

#include <chrono>

class ChronoTimer
{
public:
	enum class timeunit : int
	{
		hours,
		seconds,
		milliseconds,
		nanoseconds
	};

	// Default constructor.
	ChronoTimer() : ChronoTimer(ChronoTimer::timeunit::milliseconds) {}

	// Parametric constructor.
	ChronoTimer(ChronoTimer::timeunit tu)
	{
		this->tu = tu;
		ChronoTimer::start();
	}

	void start()
	{
		beg = std::chrono::high_resolution_clock::now();
	}

	int64_t elapsed() const
	{
		switch (tu)
		{
			case ChronoTimer::timeunit::hours: return std::chrono::duration_cast<std::chrono::hours>(std::chrono::high_resolution_clock::now() - beg).count();
			case ChronoTimer::timeunit::seconds: return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::high_resolution_clock::now() - beg).count();
			case ChronoTimer::timeunit::milliseconds: return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::high_resolution_clock::now() - beg).count();
			case ChronoTimer::timeunit::nanoseconds: return std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now() - beg).count();
		}
	}

private:
	ChronoTimer::timeunit tu;
	std::chrono::time_point<std::chrono::high_resolution_clock> beg;
};