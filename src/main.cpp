///
/// main.cpp
/// Carlos Tojal (c) 2026
///

#include <exception>
#include <string>

#include "interaction/Application.hpp"
#include "logging/Logger.hpp"

int main() {

	brake_assembly::logging::Logger::info("** Brake Assembly Renderer **");
	try {
		brake_assembly::interaction::Application application;
		application.init();
		application.run();
	} catch(const std::exception &error) {
		brake_assembly::logging::Logger::error(std::string("Application error: ") + error.what());
		return 1;
	}

	return 0;
}
