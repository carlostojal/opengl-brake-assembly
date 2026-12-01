///
/// BrakeAssemblyApplication.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeAssemblyApplication.hpp"

using namespace brake_assembly;

BrakeAssemblyApplication::BrakeAssemblyApplication(void) = default;

BrakeAssemblyApplication::~BrakeAssemblyApplication() {
	this->setScene(nullptr);
}

void BrakeAssemblyApplication::initCallback() {
	this->interaction::Application::initCallback();
	this->brakeScene_ = std::make_unique<BrakeAssemblyScene>();
	this->setScene(this->brakeScene_.get());
}

void BrakeAssemblyApplication::keyCallback(int key, int scancode, int action, int mods) {
	this->interaction::Application::keyCallback(key, scancode, action, mods);
	if(action != GLFW_PRESS || !this->brakeScene_) {
		return;
	}
	if(key == GLFW_KEY_1) {
		this->brakeScene_->setRenderMode(RenderMode::Engineering);
	} else if(key == GLFW_KEY_2) {
		this->brakeScene_->setRenderMode(RenderMode::Realistic);
	}
}
