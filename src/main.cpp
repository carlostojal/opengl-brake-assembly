#include <exception>
#include <string>

#include "interaction/Application.hpp"
#include "logging/Logger.hpp"

///
/// main.cpp
/// Carlos Tojal (c) 2026
///

int main() {

	brake_assembly::Logger::info("** Brake Assembly Renderer **");
	try {
		brake_assembly::Application application;
		application.init();
		application.run();
	} catch(const std::exception &error) {
		brake_assembly::Logger::error(std::string("Application error: ") + error.what());
		return 1;
	}

	return 0;
}
