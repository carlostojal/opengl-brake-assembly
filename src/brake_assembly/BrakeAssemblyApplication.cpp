///
/// BrakeAssemblyApplication.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeAssemblyApplication.hpp"

using namespace brake_assembly;

BrakeAssemblyApplication::BrakeAssemblyApplication(void)
	: orbiting_(false), lastCursorX_(0.0), lastCursorY_(0.0) {}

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

void BrakeAssemblyApplication::cursorCallback(double xpos, double ypos) {
	if(this->orbiting_ && this->brakeScene_) {
		const float sensitivity = 0.3f;
		const float yaw = static_cast<float>(xpos - this->lastCursorX_) * -sensitivity;
		const float pitch = static_cast<float>(ypos - this->lastCursorY_) * sensitivity;
		this->brakeScene_->getCameraController()->orbit(yaw, pitch);
	}
	this->lastCursorX_ = xpos;
	this->lastCursorY_ = ypos;
}

void BrakeAssemblyApplication::mouseButtonCallback(int button, int action, int mods) {
	this->interaction::Application::mouseButtonCallback(button, action, mods);
	if(button != GLFW_MOUSE_BUTTON_RIGHT) {
		return;
	}
	if(action == GLFW_PRESS && this->brakeScene_) {
		glfwGetCursorPos(this->getWindow(), &this->lastCursorX_, &this->lastCursorY_);
		this->orbiting_ = true;
	} else if(action == GLFW_RELEASE) {
		this->orbiting_ = false;
	}
}

void BrakeAssemblyApplication::scrollCallback(double xoffset, double yoffset) {
	this->interaction::Application::scrollCallback(xoffset, yoffset);
	if(this->brakeScene_ && yoffset != 0.0) {
		this->brakeScene_->getCameraController()->zoom(static_cast<float>(yoffset) * 0.1f);
	}
}
