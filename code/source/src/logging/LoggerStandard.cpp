///
/// LoggerStandard.cpp
/// Carlos Tojal (c) 2026
///

#include "Logger.hpp"

#include <iostream>

using namespace brake_assembly::logging;

void Logger::debug(const std::string &message) {
#ifndef NDEBUG
	std::clog << "[debug] " << message << '\n';
#else
	(void)message;
#endif
}

void Logger::info(const std::string &message) {
	std::clog << "[info] " << message << '\n';
}

void Logger::warning(const std::string &message) {
	std::clog << "[warning] " << message << '\n';
}

void Logger::error(const std::string &message) {
	std::cerr << "[error] " << message << '\n';
}
