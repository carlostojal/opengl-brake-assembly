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
		 * The same limits apply to the visible height in orthographic mode.
		 */
		explicit OrbitCameraController(const std::shared_ptr<Camera>& camera,
			const glm::vec3& target = glm::vec3(0.0f),
			float minimumDistance = 0.01f, float maximumDistance = 100.0f);

		/**
		 * @brief Set the orbital target and orient the camera towards it without moving it.
		 * @param target Finite target, distinct from the camera position and not vertically aligned with it.
		 */
		void setTarget(const glm::vec3& target);

		/**
		 * @brief Orbit around the target while preserving distance and looking at it.
		 * @param yawDelta Horizontal rotation in degrees around world +Y.
		 * @param pitchDelta Rotation in degrees towards camera-local +Y, with no pole clamp.
		 */
		void orbit(float yawDelta, float pitchDelta);

		/**
		 * @brief Zoom linearly, using distance in perspective and visible height in orthographic mode.
		 * @param amount Finite zoom amount. Positive zooms in; negative zooms out.
		 */
		void zoom(float amount);

	private:
		/// Controlled camera; its pose is the single source of orbital distance and angles.
		std::shared_ptr<Camera> camera_;
		/// Fixed world-space orbital target.
		glm::vec3 target_;
		/// Lower limit for camera distance or orthographic height.
		float minimumDistance_;
		/// Upper limit for camera distance or orthographic height.
		float maximumDistance_;
	};
}

#endif // BRAKE_ASSEMBLY_ORBIT_CAMERA_CONTROLLER_HPP
