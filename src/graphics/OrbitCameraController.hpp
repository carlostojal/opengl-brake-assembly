///
/// OrbitCameraController.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_ORBIT_CAMERA_CONTROLLER_HPP
#define BRAKE_ASSEMBLY_ORBIT_CAMERA_CONTROLLER_HPP

#include "Camera.hpp"

#include <memory>

namespace brake_assembly::graphics {

	/**
	 * @class OrbitCameraController
	 * @brief Controls orbit, zoom and projection switching around a fixed target, without input dependencies.
	 */
	class OrbitCameraController {
	public:
		/**
		 * @brief Attach to a camera and orient it towards an orbital target using world +Y as up.
		 * @param camera Non-null camera to control.
		 * @param target Finite orbital target, distinct from the camera position.
		 * @param minimumDistance Positive minimum perspective zoom distance.
		 * @param maximumDistance Maximum perspective zoom distance, greater than minimumDistance.
		 * The same limits apply to the equivalent perspective distance in orthographic mode.
		 * @throws std::invalid_argument If the camera, zoom limits or target are invalid.
		 */
		explicit OrbitCameraController(const std::shared_ptr<Camera>& camera,
			const glm::vec3& target = glm::vec3(0.0f),
			float minimumDistance = 0.01f, float maximumDistance = 100.0f);

		/**
		 * @brief Get the controlled camera.
		 * @return Shared camera pointer.
		 */
		const std::shared_ptr<Camera>& getCamera(void) const;

		/**
		 * @brief Set the orbital target and orient the camera towards it without moving it.
		 * @param target Finite target, distinct from the camera position and not vertically aligned with it.
		 * @throws std::invalid_argument If the target cannot define a valid view.
		 */
		void setTarget(const glm::vec3& target);

		/**
		 * @brief Get the orbital target in world coordinates.
		 * @return Const reference to the target.
		 */
		const glm::vec3& getTarget(void) const;

		/**
		 * @brief Orbit around the target while preserving distance and looking at it.
		 * @param yawDelta Horizontal rotation in degrees around world +Y.
		 * @param pitchDelta Elevation change in degrees, clamped to [-89, 89] to avoid pole flips.
		 * @throws std::invalid_argument If an angle is non-finite or the camera is at the target.
		 */
		void orbit(float yawDelta, float pitchDelta);

		/**
		 * @brief Zoom exponentially, using distance in perspective and visible height in orthographic mode.
		 * @param amount Finite zoom amount. Positive zooms in; negative zooms out.
		 * @throws std::invalid_argument If the amount or camera distance is invalid.
		 */
		void zoom(float amount);

		/**
		 * @brief Switch projection while preserving framing at the orbital target.
		 * @param type Projection type to activate.
		 * @throws std::invalid_argument If the projection or focus point is invalid.
		 */
		void setProjectionType(ProjectionType type);

	private:
		/// Controlled camera; its pose is the single source of orbital distance and angles.
		std::shared_ptr<Camera> camera_;
		/// Fixed world-space orbital target.
		glm::vec3 target_;
		/// Lower limit for actual or equivalent perspective zoom distance.
		float minimumDistance_;
		/// Upper limit for actual or equivalent perspective zoom distance.
		float maximumDistance_;
	};
}

#endif // BRAKE_ASSEMBLY_ORBIT_CAMERA_CONTROLLER_HPP
