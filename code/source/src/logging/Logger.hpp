///
/// Logger.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_LOGGER_HPP
#define BRAKE_ASSEMBLY_LOGGER_HPP

#include <string>

namespace brake_assembly::logging {

	/**
	 * @brief Writes application messages to the standard streams.
	 */
	class Logger {
	public:
		static void debug(const std::string &message);
		static void info(const std::string &message);
		static void warning(const std::string &message);
		static void error(const std::string &message);
	};
}

#endif // BRAKE_ASSEMBLY_LOGGER_HPP
