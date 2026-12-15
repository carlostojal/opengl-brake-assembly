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
		 * @brief Set the scene updated and rendered by the display callback.
		 * @param scene Non-owning pointer to the scene, or nullptr to stop rendering.
		 * The scene must remain alive while attached. Changing it clears the captured press.
		 */
		void setScene(graphics::Scene* scene);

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

		/**
		 * @brief Pick on left press and send release to the same node, regardless of cursor position.
		 * @param button GLFW mouse button code; other buttons are only logged.
		 * @param action GLFW press or release action.
		 * @param mods Active modifier flags.
		 */
		virtual void mouseButtonCallback(int button, int action, int mods);
		virtual void scrollCallback(double xoffset, double yoffset);

		/**
		 * @brief Convert a window-space click to framebuffer pixels and resolve the visible object.
		 * Read the active scene IDs after rendering and before swapping the back buffer.
		 * @param xpos Cursor horizontal position measured from the window's left edge.
		 * @param ypos Cursor vertical position measured from the window's top edge.
		 * @return Clicked object, or nullptr for background, outside clicks or a minimized window.
		 */
		graphics::SceneObject* pickObject(double xpos, double ypos);

		/**
		 * @brief Forward vertical scroll to the picked object's callback, if assigned.
		 * Used by scrollCallback and by specializations that provide a fallback.
		 * @param xoffset Horizontal scroll amount, logged but not forwarded to the object.
		 * @param yoffset Vertical scroll amount passed to the object.
		 * @return True if an object handled a nonzero vertical scroll.
		 */
		bool dispatchScroll(double xoffset, double yoffset);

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
		graphics::Scene* scene_;
		/// Non-owning left-press recipient; cleared when changing the active scene.
		graphics::SceneObject* pressedObject_ = nullptr;

		void setupCallbacks();
		void cleanup() noexcept;
	};
}

#endif // BRAKE_ASSEMBLY_APPLICATION_HPP
