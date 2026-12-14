///
/// BrakeAssemblyApplication.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeAssemblyApplication.hpp"
#include "logging/Logger.hpp"

#include <cmath>
#include <utility>

using namespace brake_assembly;

BrakeAssemblyApplication::BrakeAssemblyApplication(void)
	: orbiting_(false), lastCursorX_(0.0), lastCursorY_(0.0) {}

BrakeAssemblyApplication::~BrakeAssemblyApplication() {
	this->setScene(nullptr);
}

void BrakeAssemblyApplication::initCallback() {
	this->interaction::Application::initCallback();
	// Keep resource creation local so a failure releases resources before the base closes the context.
	std::unique_ptr<BrakeAssemblyScene> scene = std::make_unique<BrakeAssemblyScene>();
	std::unique_ptr<graphics::Shader> pickingShader = std::make_unique<graphics::Shader>(
		"assets/shaders/picking-vs.glsl", "assets/shaders/picking-fs.glsl");
	pickingShader->bindUniformBlock("Camera", 0);
	this->brakeScene_ = std::move(scene);
	this->pickingShader_ = std::move(pickingShader);
	this->setScene(this->brakeScene_.get());
}

void BrakeAssemblyApplication::displayCallback(double elapsed) {
	if(this->brakeScene_) {
		this->brakeScene_->update(elapsed);
	}
	this->interaction::Application::displayCallback(elapsed);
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
	if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE && this->brakeScene_) {
		this->brakeScene_->releaseBrake();
		return;
	}
	if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS && this->brakeScene_) {
		double xpos = 0.0;
		double ypos = 0.0;
		glfwGetCursorPos(this->getWindow(), &xpos, &ypos);
		graphics::SceneObject* object = this->pickObject(xpos, ypos);
		if(object) {
			logging::Logger::info("Object clicked: " + object->getName());
			this->brakeScene_->handleObjectClick(object->getID());
		}
		return;
	}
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
		double xpos = 0.0;
		double ypos = 0.0;
		glfwGetCursorPos(this->getWindow(), &xpos, &ypos);
		graphics::SceneObject* object = this->pickObject(xpos, ypos);
		if(object && this->brakeScene_->handleObjectScroll(object->getID(), yoffset)) {
			return;
		}
		this->brakeScene_->getCameraController()->zoom(static_cast<float>(yoffset) * 0.1f);
	}
}

graphics::SceneObject* BrakeAssemblyApplication::pickObject(double xpos, double ypos) {
	if(!this->brakeScene_ || !this->pickingShader_ || !std::isfinite(xpos) || !std::isfinite(ypos)) {
		return nullptr;
	}
	int windowWidth = 0;
	int windowHeight = 0;
	int framebufferWidth = 0;
	int framebufferHeight = 0;
	glfwGetWindowSize(this->getWindow(), &windowWidth, &windowHeight);
	glfwGetFramebufferSize(this->getWindow(), &framebufferWidth, &framebufferHeight);
	if(windowWidth <= 0 || windowHeight <= 0 || framebufferWidth <= 0 || framebufferHeight <= 0 ||
		xpos < 0.0 || ypos < 0.0 || xpos >= windowWidth || ypos >= windowHeight) {
		return nullptr;
	}
	const int x = static_cast<int>(xpos * framebufferWidth / windowWidth);
	const int y = framebufferHeight - 1 - static_cast<int>(ypos * framebufferHeight / windowHeight);
	this->pickingBuffer_.resize(framebufferWidth, framebufferHeight);
	const std::uint32_t id = this->pickingBuffer_.pick(*this->brakeScene_, *this->pickingShader_, x, y);
	return id == 0 ? nullptr : this->brakeScene_->findNodeByID(id);
}
