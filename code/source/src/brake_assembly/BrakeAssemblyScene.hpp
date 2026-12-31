///
/// BrakeAssemblyScene.hpp
/// Carlos Tojal (c) 2026
///

#ifndef __BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_SCENE_HPP__
#define __BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_SCENE_HPP__

#include "graphics/Scene.hpp"
#include "graphics/OrbitCameraController.hpp"
#include "BoltAnimation.hpp"
#include "BrakeDiskAnimation.hpp"
#include "CP5119BrakeCaliperDynamics.hpp"

#include <unordered_map>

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
		 * Load shading programs and start in engineering mode with Gooch and orthographic projection.
		 * Disk and Bolt are children of Hub. Caliper is a child of the scene root.
		 * A current OpenGL context and initialized GLEW are required.
		 * @throws std::runtime_error If loading meshes, compiling shaders or creating buffers fails.
		 */
		BrakeAssemblyScene(void);

		/**
		 * @brief Apply mode shaders and select the camera projection.
		 * With lighting enabled, Realistic mode uses one Blinn-Phong shader, with per-material normal sources.
		 * Orientation, materials and lighting are preserved.
		 * Each projection retains its own zoom. Shader programs are reused.
		 * @param mode Engineering for Gooch and orthographic, or Realistic for Blinn-Phong and perspective.
		 */
		void setRenderMode(RenderMode mode);

		/// Switch between the active lighting model and base material colors.
		void toggleLighting(void);

		/// Switch between the default and grazing directional light angles.
		void toggleLightDirection(void);

		/**
		 * @brief Get the generic controller used for orbit, zoom and projection switching.
		 * @return Shared orbital camera controller.
		 */
		const std::shared_ptr<graphics::OrbitCameraController>& getCameraController(void) const;

		/**
		 * @brief Inspect the brake state and fixed friction and contact parameters.
		 * @return Const reference to the graphics-independent caliper dynamics.
		 */
		const physics::BrakeCaliperDynamics& getCaliperDynamics(void) const;

		/**
		 * @brief Get disk mass properties, angular velocity and accumulated angle.
		 * @return Const reference to the graphics-independent disk dynamics.
		 */
		const physics::BrakeDiskDynamics& getDiskDynamics(void) const;

	private:
		/// Hydraulic pressure applied while the caliper is pressed, in pascals.
		static constexpr double brakePressure_ = 9000.0;

		// Mostly frontal light from above and the right (+Z, +Y, +X).
		inline static const glm::vec3 defaultLightDirection_{-0.3f, -0.6f, -1.0f};

		// More oblique light from the right, retaining frontal illumination to reveal the grooves.
		inline static const glm::vec3 grazingLightDirection_{-1.0f, -0.35f, -0.85f};

		void applySurfaceShaders(void);

		/// Active combination of shading and camera projection.
		RenderMode renderMode_;
		bool lightingEnabled_ = true;
		bool grazingLight_ = false;
		/// Maximum-force brake contributing resisting torque to the disk animation.
		CP5119BrakeCaliperDynamics caliperDynamics_;
		/// Cached program for unlit base material colors.
		std::shared_ptr<graphics::Shader> baseShader_;
		/// Cached Gooch program used by engineering mode.
		std::shared_ptr<graphics::Shader> goochShader_;
		// cached program for expanded black back faces in engineering mode.
		std::shared_ptr<graphics::Shader> outlineShader_;
		/// Cached Blinn-Phong program used by realistic mode.
		std::shared_ptr<graphics::Shader> blinnPhongShader_;
		/// Generic orbital controller around the assembly center, without pan support.
		std::shared_ptr<graphics::OrbitCameraController> cameraController_;
		/// Per-object animations, destroyed before the base scene releases their objects.
		std::unordered_map<std::uint32_t, BoltAnimation> boltAnimations_;
		/// Applies disk rotation to the hub while leaving the caliper fixed.
		std::unique_ptr<BrakeDiskAnimation> diskAnimation_;
	};
}

#endif // __BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_SCENE_HPP__
