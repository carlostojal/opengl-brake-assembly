///
/// BrakeAssemblyApplication.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeAssemblyApplication.hpp"
#include <utility>

using namespace brake_assembly;

BrakeAssemblyApplication::BrakeAssemblyApplication(void)
	: rightMouseButtonPressed_(false), lastCursorX_(0.0), lastCursorY_(0.0) {}

BrakeAssemblyApplication::~BrakeAssemblyApplication() {
	this->setScene(nullptr);
}

void BrakeAssemblyApplication::initCallback() {
	this->interaction::Application::initCallback();
	// Keep resource creation local so a failure releases resources before the base closes the context.
	std::unique_ptr<BrakeAssemblyScene> scene = std::make_unique<BrakeAssemblyScene>();
	this->brakeScene_ = std::move(scene);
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
	} else if(key == GLFW_KEY_L) {
		this->brakeScene_->toggleLighting();
	} else if(key == GLFW_KEY_K) {
		this->brakeScene_->toggleLightDirection();
	}
}

void BrakeAssemblyApplication::cursorCallback(double xpos, double ypos) {
	if(this->rightMouseButtonPressed_ && this->brakeScene_) {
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
		this->rightMouseButtonPressed_ = true;
	} else if(action == GLFW_RELEASE) {
		this->rightMouseButtonPressed_ = false;
	}
}

void BrakeAssemblyApplication::scrollCallback(double xoffset, double yoffset) {
	if(this->dispatchScroll(xoffset, yoffset)) {
		return;
	}
	if(this->brakeScene_ && yoffset != 0.0) {
		this->brakeScene_->getCameraController()->zoom(static_cast<float>(yoffset) * 0.1f);
	}
}
