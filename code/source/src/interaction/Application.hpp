///
/// Application.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_APPLICATION_HPP
#define BRAKE_ASSEMBLY_APPLICATION_HPP

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <string>
#include "graphics/Scene.hpp"

namespace brake_assembly::interaction {

	/**
	 * @class Application
	 * @brief Application window context.
	 */
	class Application {
	public:
		/**
		 * @brief Constructor.
		 * @param width Initial window width.
		 * @param height Initial window height.
		 * @param title Default window title.
		 */
		Application(int width = 1280, int height = 720,
			const std::string &title = "Brake Assembly Renderer", bool vsync = true);

		/// Destructor.
		virtual ~Application();

		Application(const Application &) = delete;
		Application &operator=(const Application &) = delete;
		Application(Application &&) = delete;
		Application &operator=(Application &&) = delete;

		/**
		 * @brief Initialize the window.
		 */
		void init();

		/**
		 * @brief Window rendering loop.
		 */
		void run();

		/**
		 * @brief Set the scene rendered by the display callback.
		 * @param scene Non-owning pointer to the scene, or nullptr to stop rendering.
		 * The scene must remain alive while the application renders it.
		 */
		void setScene(const graphics::Scene* scene);

		/**
		 * @brief Close the window.
		 */
		void close();

		/**
		 * @brief Get the window context.
		 * @return Pointer to window.
		 */
		GLFWwindow *getWindow() const;

		/**
		 * @brief Get framebuffer width.
		 * @return Framebuffer width.
		 */
		int getFramebufferWidth() const;

		/**
		 * @brief Get framebuffer height.
		 * @return Framebuffer height.
		 */
		int getFramebufferHeight() const;

	protected:
		virtual void initCallback();
		virtual void displayCallback(double elapsed);
		virtual void windowCloseCallback();
		virtual void windowSizeCallback(int width, int height);
		virtual void cursorCallback(double xpos, double ypos);
		virtual void keyCallback(int key, int scancode, int action, int mods);
		virtual void mouseButtonCallback(int button, int action, int mods);
		virtual void scrollCallback(double xoffset, double yoffset);

	private:
		GLFWwindow *window_;
		int windowWidth_;
		int windowHeight_;
		int framebufferWidth_;
		int framebufferHeight_;
		std::string title_;
		bool vsync_;
		bool glfwInitialized_;
		bool initialized_;
		const graphics::Scene* scene_;

		void setupCallbacks();
		void cleanup() noexcept;
	};
}

#endif // BRAKE_ASSEMBLY_APPLICATION_HPP
