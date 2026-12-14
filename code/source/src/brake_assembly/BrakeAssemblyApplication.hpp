///
/// BrakeAssemblyApplication.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_APPLICATION_HPP
#define BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_APPLICATION_HPP

#include "interaction/Application.hpp"
#include "BrakeAssemblyScene.hpp"
#include "graphics/PickingBuffer.hpp"
#include "graphics/Shader.hpp"

#include <memory>

namespace brake_assembly {

	/**
	 * @class BrakeAssemblyApplication
	 * @brief Creates the brake assembly scene and handles its rendering mode shortcuts.
	 */
	class BrakeAssemblyApplication : public interaction::Application {
	public:
		/**
		 * @brief Construct the application. Scene resources are created during initialization.
		 */
		BrakeAssemblyApplication(void);

		/**
		 * @brief Detach and destroy the scene before the base class closes the OpenGL context.
		 */
		~BrakeAssemblyApplication() override;

	protected:
		/**
		 * @brief Create and attach the scene after the OpenGL context is initialized.
		 * @throws std::runtime_error If loading scene resources fails.
		 */
		void initCallback() override;

		/**
		 * @brief Advance rotor dynamics, braking and bolt animations, then render the scene.
		 * @param elapsed Elapsed frame time in seconds.
		 */
		void displayCallback(double elapsed) override;

		/**
		 * @brief Select engineering with 1 or realistic with 2, preserving the base Escape handler.
		 * Only press events change modes; releases and key repeats are ignored.
		 * @param key GLFW key code.
		 * @param scancode Platform key scancode.
		 * @param action GLFW press, release or repeat action.
		 * @param mods Active modifier key flags.
		 */
		void keyCallback(int key, int scancode, int action, int mods) override;

		/**
		 * @brief Orbit around the assembly while the right mouse button is held.
		 * @param xpos Cursor horizontal position in window coordinates.
		 * @param ypos Cursor vertical position in window coordinates.
		 */
		void cursorCallback(double xpos, double ypos) override;

		/**
		 * @brief Pick and log left presses, toggle bolts or hold braking pressure when pressing the caliper.
		 * Left release stops braking anywhere; the right button controls orbital dragging.
		 * @param button GLFW mouse button code.
		 * @param action GLFW press or release action.
		 * @param mods Active modifier key flags.
		 */
		void mouseButtonCallback(int button, int action, int mods) override;

		/**
		 * @brief Apply rotor impulse when scrolling over the disk; otherwise zoom the camera.
		 * @param xoffset Horizontal scroll amount, ignored for camera movement.
		 * @param yoffset Signed vertical scroll amount. Positive accelerates local +Z rotation or zooms in.
		 */
		void scrollCallback(double xoffset, double yoffset) override;

	private:
		/// Owned scene, destroyed before the Application base and its OpenGL context.
		std::unique_ptr<BrakeAssemblyScene> brakeScene_;
		/// Dedicated ID shader, independent of the selected surface rendering mode.
		std::unique_ptr<graphics::Shader> pickingShader_;
		/// Offscreen ID buffer, allocated on demand and resized to framebuffer resolution.
		graphics::PickingBuffer pickingBuffer_;
		/// Whether the right mouse button is currently dragging the camera.
		bool orbiting_;
		/// Last cursor horizontal position, used to calculate drag movement.
		double lastCursorX_;
		/// Last cursor vertical position, used to calculate drag movement.
		double lastCursorY_;

		/**
		 * @brief Convert a window-space click to framebuffer pixels and resolve the visible object.
		 * @param xpos Cursor horizontal position measured from the window's left edge.
		 * @param ypos Cursor vertical position measured from the window's top edge.
		 * @return Clicked object, or nullptr for background, outside clicks or a minimized window.
		 */
		graphics::SceneObject* pickObject(double xpos, double ypos);
	};
}

#endif // BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_APPLICATION_HPP
