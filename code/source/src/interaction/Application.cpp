///
/// Application.cpp
/// Carlos Tojal (c) 2026
///

#include "Application.hpp"
#include "logging/Logger.hpp"

#include <stdexcept>

using namespace brake_assembly::interaction;

Application::Application(int width, int height, const std::string &title, bool vsync)
	: window_(nullptr), windowWidth_(width), windowHeight_(height),
	  framebufferWidth_(0), framebufferHeight_(0), title_(title), vsync_(vsync),
	  glfwInitialized_(false), initialized_(false), scene_(nullptr) {
	if(width <= 0 || height <= 0) {
		throw std::invalid_argument("Window dimensions must be positive.");
	}
}

Application::~Application() {
	this->cleanup();
}

void Application::cleanup() noexcept {
	brake_assembly::logging::Logger::info("Cleaning up window context...");
	this->initialized_ = false;
	if(this->window_) {
		glfwDestroyWindow(this->window_);
		this->window_ = nullptr;
	}
	if(this->glfwInitialized_) {
		glfwTerminate();
		this->glfwInitialized_ = false;
	}
	brake_assembly::logging::Logger::info("Window context cleanup done.");
}

void Application::init() {
	if(this->initialized_) {
		return;
	}

	brake_assembly::logging::Logger::info("Initializing window...");

	try {
		glfwSetErrorCallback([](int, const char *description) {
			brake_assembly::logging::Logger::error(std::string("GLFW error: ") + description);
		});
		if(!glfwInit()) {
			throw std::runtime_error("Failed to initialize GLFW.");
		}
		this->glfwInitialized_ = true;
		glfwDefaultWindowHints();
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
		glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		this->window_ = glfwCreateWindow(this->windowWidth_, this->windowHeight_, this->title_.c_str(), nullptr, nullptr);
		if(!this->window_) {
			throw std::runtime_error("Failed to create GLFW window.");
		}
		glfwMakeContextCurrent(this->window_);
		glfwSwapInterval(this->vsync_ ? 1 : 0);

		glewExperimental = GL_TRUE;
		const GLenum result = glewInit();
		if(result != GLEW_OK) {
			throw std::runtime_error(std::string("Failed to initialize GLEW: ") +
				reinterpret_cast<const char *>(glewGetErrorString(result)));
		}
		// GLEW may leave GL_INVALID_ENUM after probing a core context.
		while(glGetError() != GL_NO_ERROR) {}

		glfwGetFramebufferSize(this->window_, &this->framebufferWidth_, &this->framebufferHeight_);
		glViewport(0, 0, this->framebufferWidth_, this->framebufferHeight_);
		glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // clear to white
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LEQUAL);
		glDepthMask(GL_TRUE);
		glClearDepth(1.0);
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);
		this->setupCallbacks();
		this->initCallback();
		this->initialized_ = true;
	} catch(...) {
		this->cleanup();
		throw;
	}

	brake_assembly::logging::Logger::info("Window initialization done.");
}

void Application::setupCallbacks() {
	brake_assembly::logging::Logger::info("Registering window callbacks...");
	glfwSetWindowUserPointer(this->window_, this);
	glfwSetFramebufferSizeCallback(this->window_, [](GLFWwindow *window, int width, int height) {
		Application *app = static_cast<Application *>(glfwGetWindowUserPointer(window));
		app->framebufferWidth_ = width;
		app->framebufferHeight_ = height;
		glViewport(0, 0, width, height);
		app->windowSizeCallback(width, height);
	});
	glfwSetWindowCloseCallback(this->window_, [](GLFWwindow *window) {
		static_cast<Application *>(glfwGetWindowUserPointer(window))->windowCloseCallback();
	});
	glfwSetKeyCallback(this->window_, [](GLFWwindow *window, int key, int scancode, int action, int mods) {
		static_cast<Application *>(glfwGetWindowUserPointer(window))->keyCallback(key, scancode, action, mods);
	});
	glfwSetCursorPosCallback(this->window_, [](GLFWwindow *window, double xpos, double ypos) {
		static_cast<Application *>(glfwGetWindowUserPointer(window))->cursorCallback(xpos, ypos);
	});
	glfwSetMouseButtonCallback(this->window_, [](GLFWwindow *window, int button, int action, int mods) {
		static_cast<Application *>(glfwGetWindowUserPointer(window))->mouseButtonCallback(button, action, mods);
	});
	glfwSetScrollCallback(this->window_, [](GLFWwindow *window, double xoffset, double yoffset) {
		static_cast<Application *>(glfwGetWindowUserPointer(window))->scrollCallback(xoffset, yoffset);
	});
	brake_assembly::logging::Logger::info("Window callbacks registered.");
}

void Application::run() {
	brake_assembly::logging::Logger::info("Starting window...");
	if(!this->initialized_) {
		throw std::logic_error("Call init() before run().");
	}
	glfwMakeContextCurrent(this->window_);
	double lastTime = glfwGetTime();
	while(!glfwWindowShouldClose(this->window_)) {
		const double time = glfwGetTime();
		const double elapsed = time - lastTime;
		lastTime = time;
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		this->displayCallback(elapsed);
		glfwSwapBuffers(this->window_);
		glfwPollEvents();
	}
	// Keep the context alive until destruction so scene resources can be released.
}

void Application::close() {
	brake_assembly::logging::Logger::info("Closing window...");
	if(this->window_) {
		glfwSetWindowShouldClose(this->window_, GLFW_TRUE);
	}
	brake_assembly::logging::Logger::info("Window requested to close.");
}

void Application::keyCallback(int key, int scancode, int action, int mods) {
	brake_assembly::logging::Logger::info("Key event: key=" + std::to_string(key) +
		", scancode=" + std::to_string(scancode) +
		", action=" + std::to_string(action) + ", mods=" + std::to_string(mods));
	if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		this->close();
	}
}

GLFWwindow *Application::getWindow() const {
	return this->window_;
}

int Application::getFramebufferWidth() const {
	return this->framebufferWidth_;
}

int Application::getFramebufferHeight() const {
	return this->framebufferHeight_;
}

void Application::initCallback() {
	brake_assembly::logging::Logger::info("Application initialization callback.");
}

void Application::setScene(const graphics::Scene* scene) {
	this->scene_ = scene;
}

void Application::displayCallback(double) {
	if(this->scene_) {
		this->scene_->render();
	}
}

void Application::windowCloseCallback() {
	brake_assembly::logging::Logger::info("Window close event.");
}

void Application::windowSizeCallback(int width, int height) {
	brake_assembly::logging::Logger::info("Framebuffer resize event: width=" + std::to_string(width) +
		", height=" + std::to_string(height));
}

void Application::cursorCallback(double, double) {}

void Application::mouseButtonCallback(int button, int action, int mods) {
	brake_assembly::logging::Logger::info("Mouse button event: button=" + std::to_string(button) +
		", action=" + std::to_string(action) + ", mods=" + std::to_string(mods));
}

void Application::scrollCallback(double xoffset, double yoffset) {
	brake_assembly::logging::Logger::info("Scroll event: xoffset=" + std::to_string(xoffset) +
		", yoffset=" + std::to_string(yoffset));
}
