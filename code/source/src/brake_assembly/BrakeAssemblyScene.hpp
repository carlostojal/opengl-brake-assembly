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
		 * With lighting enabled, Realistic mode assigns procedural machining marks to the disk only.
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
		 * @brief Update rotor dynamics and independent bolt animations before rendering the scene.
		 * @param elapsedSeconds Finite, nonnegative elapsed time in seconds.
		 * @throws std::invalid_argument If elapsed time is negative or non-finite.
		 */
		void update(double elapsedSeconds);

		/**
		 * @brief Apply test pressure on a caliper press, or toggle an animated bolt.
		 * @param id Pressed scene object identifier. Other components are ignored.
		 */
		void handleObjectClick(std::uint32_t id);

		/**
		 * @brief Release the brake regardless of the current cursor position.
		 */
		void releaseBrake(void);

		/**
		 * @brief Inspect the brake state and fixed friction and contact parameters.
		 * @return Const reference to the graphics-independent caliper dynamics.
		 */
		const physics::BrakeCaliperDynamics& getCaliperDynamics(void) const;

		/**
		 * @brief Apply angular impulse proportional to scroll when the visible object is the disk.
		 * @param id Picked scene object identifier.
		 * @param scrollOffset Signed vertical scroll displacement; its magnitude is preserved.
		 * @return True if the disk consumed the scroll, or false to allow camera zoom elsewhere.
		 * @throws std::invalid_argument If the consumed scroll produces a non-finite impulse.
		 */
		bool handleObjectScroll(std::uint32_t id, double scrollOffset);

		/**
		 * @brief Get disk mass properties, angular velocity and accumulated angle.
		 * @return Const reference to the graphics-independent disk dynamics.
		 */
		const physics::BrakeDiskDynamics& getDiskDynamics(void) const;

	private:
		inline static const glm::vec3 defaultLightDirection_{-0.3f, -0.6f, -1.0f};
		inline static const glm::vec3 grazingLightDirection_{-1.0f, -0.2f, -0.25f};

		void applySurfaceShaders(void);

		/// Active combination of shading and camera projection.
		RenderMode renderMode_;
		bool lightingEnabled_ = true;
		bool grazingLight_ = false;
		/// ID of the visible disk surface accepting scroll impulses.
		std::uint32_t diskID_;
		/// ID of the caliper accepting a held left-button press.
		std::uint32_t caliperID_;
		/// Maximum-force brake contributing resisting torque to the disk animation.
		CP5119BrakeCaliperDynamics caliperDynamics_;
		/// Cached program for unlit base material colors.
		std::shared_ptr<graphics::Shader> baseShader_;
		/// Cached Gooch program used by engineering mode.
		std::shared_ptr<graphics::Shader> goochShader_;
		/// Cached Blinn-Phong program used by realistic mode.
		std::shared_ptr<graphics::Shader> blinnPhongShader_;
		/// Blinn-Phong with procedural machining grooves, used only by the realistic disk.
		std::shared_ptr<graphics::Shader> diskShader_;
		/// Generic orbital controller around the assembly center, without pan support.
		std::shared_ptr<graphics::OrbitCameraController> cameraController_;
		/// Per-object animations, destroyed before the base scene releases their objects.
		std::unordered_map<std::uint32_t, BoltAnimation> boltAnimations_;
		/// Applies disk rotation to the hub while leaving the caliper fixed.
		std::unique_ptr<BrakeDiskAnimation> diskAnimation_;
	};
}

#endif // __BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_SCENE_HPP__
