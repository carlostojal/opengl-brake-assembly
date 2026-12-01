///
/// BrakeAssemblyScene.hpp
/// Carlos Tojal (c) 2026
///

#ifndef __BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_SCENE_HPP__
#define __BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_SCENE_HPP__

#include "graphics/Scene.hpp"
#include "graphics/OrbitCameraController.hpp"

namespace brake_assembly {

	/**
	 * @brief Rendering modes combining a surface shader and camera projection.
	 */
	enum class RenderMode {
		Engineering,
		Realistic
	};

	/**
	 * @class BrakeAssemblyScene
	 * @brief Brake assembly rendering scene.
	 */
	class BrakeAssemblyScene : public graphics::Scene {

	public:
		/**
		 * @brief Initialize the brake assembly scene.
		 * Load both shaders and start in engineering mode with Gooch and orthographic projection.
		 * Disk and Bolt are children of Hub. Caliper is a child of the scene root.
		 * A current OpenGL context and initialized GLEW are required.
		 * @throws std::runtime_error If loading meshes, compiling shaders or creating buffers fails.
		 */
		BrakeAssemblyScene(void);

		/**
		 * @brief Apply the mode shader to all existing objects and select its camera projection.
		 * Framing at the orbital target, orientation, materials and lighting are preserved.
		 * Camera distance may change to match the perspective field of view. Shader programs are reused.
		 * @param mode Engineering for Gooch and orthographic, or Realistic for Blinn-Phong and perspective.
		 * @throws std::invalid_argument If the rendering mode is invalid.
		 * @throws std::logic_error If the scene camera does not match the orbital controller.
		 */
		void setRenderMode(RenderMode mode);

		/**
		 * @brief Get the active rendering mode.
		 * @return Active rendering mode.
		 */
		RenderMode getRenderMode(void) const;

		/**
		 * @brief Get the generic controller used for orbit, zoom and projection switching.
		 * @return Shared orbital camera controller.
		 */
		const std::shared_ptr<graphics::OrbitCameraController>& getCameraController(void) const;

	private:
		/// Active combination of shading and camera projection.
		RenderMode renderMode_;
		/// Cached Gooch program used by engineering mode.
		std::shared_ptr<graphics::Shader> goochShader_;
		/// Cached Blinn-Phong program used by realistic mode.
		std::shared_ptr<graphics::Shader> blinnPhongShader_;
		/// Generic orbital controller around the assembly center, without pan support.
		std::shared_ptr<graphics::OrbitCameraController> cameraController_;
	};
}

#endif // __BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_SCENE_HPP__
