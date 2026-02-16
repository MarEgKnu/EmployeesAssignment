#pragma once

#include <chrono>

std::chrono::sys_days TodaySysDays() {
	auto now = std::chrono::system_clock::now();
	auto today = std::chrono::time_point_cast<std::chrono::days>(now);
	return today;
}

std::chrono::year_month_day Today() {
	auto now = std::chrono::system_clock::now();
	auto today = std::chrono::time_point_cast<std::chrono::days>(now);
	auto ymd = std::chrono::year_month_day(today);
	return ymd;
}