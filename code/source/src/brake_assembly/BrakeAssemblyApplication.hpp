///
/// BrakeAssemblyApplication.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_APPLICATION_HPP
#define BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_APPLICATION_HPP

#include "interaction/Application.hpp"
#include "BrakeAssemblyScene.hpp"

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
		 * @brief Forward object events to the base application and control orbital dragging with the right button.
		 * @param button GLFW mouse button code.
		 * @param action GLFW press or release action.
		 * @param mods Active modifier key flags.
		 */
		void mouseButtonCallback(int button, int action, int mods) override;

		/**
		 * @brief Forward scroll to the base application; zoom the camera if no object handles it.
		 * @param xoffset Horizontal scroll amount, ignored for camera movement.
		 * @param yoffset Signed vertical scroll amount. Positive accelerates local +Z rotation or zooms in.
		 */
		void scrollCallback(double xoffset, double yoffset) override;

	private:
		/// Owned scene, destroyed before the Application base and its OpenGL context.
		std::unique_ptr<BrakeAssemblyScene> brakeScene_;
		/// Whether the right mouse button is currently held down.
		bool rightMouseButtonPressed_;
		/// Last cursor horizontal position, used to calculate drag movement.
		double lastCursorX_;
		/// Last cursor vertical position, used to calculate drag movement.
		double lastCursorY_;

	};
}

#endif // BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_APPLICATION_HPP
