///
/// LoggerSpdlog.cpp
/// Carlos Tojal (c) 2026
///

#include "Logger.hpp"

#include <spdlog/spdlog.h>

using namespace brake_assembly::logging;

namespace {
	spdlog::logger &getLogger() {
		static auto logger = [] {
			auto instance = spdlog::default_logger();
#ifndef NDEBUG
			instance->set_level(spdlog::level::debug);
#endif
			return instance;
		}();
		return *logger;
	}
}

void Logger::debug(const std::string &message) {
	getLogger().debug("{}", message);
}

void Logger::info(const std::string &message) {
	getLogger().info("{}", message);
}

void Logger::warning(const std::string &message) {
	getLogger().warn("{}", message);
}

void Logger::error(const std::string &message) {
	getLogger().error("{}", message);
}
