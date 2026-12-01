///
/// main.cpp
/// Carlos Tojal (c) 2026
///

#include <exception>
#include <string>

#include "interaction/Application.hpp"
#include "BrakeAssemblyScene.hpp"
#include "logging/Logger.hpp"

int main() {

	brake_assembly::logging::Logger::info("** Brake Assembly Renderer **");
	try {

		// create the window
		brake_assembly::interaction::Application application;
		application.init();

		// create the brake assembly scene
		brake_assembly::BrakeAssemblyScene scene;
		application.setScene(&scene);
		application.run();

		application.setScene(nullptr);
	} catch(const std::exception &error) {
		brake_assembly::logging::Logger::error(std::string("Application error: ") + error.what());
		return 1;
	}

	return 0;
}
