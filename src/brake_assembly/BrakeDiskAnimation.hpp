///
/// BrakeDiskAnimation.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_BRAKE_DISK_ANIMATION_HPP
#define BRAKE_ASSEMBLY_BRAKE_DISK_ANIMATION_HPP

#include "graphics/SceneObject.hpp"
#include "MyBrakeDiskDynamics.hpp"

namespace brake_assembly {

	/**
	 * @class BrakeDiskAnimation
	 * @brief Applies disk dynamics to the hub so disk and bolt children rotate together.
	 */
	class BrakeDiskAnimation {
	public:
		/**
		 * @brief Capture the rotor object's initial local orientation and create disk dynamics at rest.
		 * @param object Hub scene object, which must outlive the animation.
		 */
		explicit BrakeDiskAnimation(graphics::SceneObject& object);

		/**
		 * @brief Apply an instantaneous signed angular impulse to the rotor.
		 * @param impulse Angular impulse in N m s.
		 * @throws std::invalid_argument If the impulse is non-finite.
		 * @throws std::overflow_error If the resulting velocity cannot be represented.
		 */
		void applyAngularImpulse(double impulse);

		/**
		 * @brief Integrate rotor dynamics and derive its local orientation from the initial pose.
		 * @param elapsedSeconds Finite, nonnegative frame time in seconds.
		 * @param netTorque Signed torque in N m, constant during this interval. Defaults to zero.
		 * @param brakingTorque Nonnegative opposing torque magnitude in N m. Defaults to zero.
		 * @throws std::invalid_argument If time or torque is invalid.
		 * @throws std::overflow_error If the resulting state cannot be represented.
		 */
		void update(double elapsedSeconds, double netTorque = 0.0, double brakingTorque = 0.0);

		/**
		 * @brief Inspect disk properties and scalar rotor state.
		 * @return Const reference to the disk dynamics.
		 */
		const physics::BrakeDiskDynamics& getDynamics(void) const;

	private:
		/// Non-owning pointer to the rotating hub, managed by the scene.
		graphics::SceneObject* object_;
		/// Graphics-independent angular motion and approximate disk inertia.
		MyBrakeDiskDynamics dynamics_;
		/// Initial local orientation, used to avoid accumulating transform errors.
		glm::quat initialOrientation_;
	};
}

#endif // BRAKE_ASSEMBLY_BRAKE_DISK_ANIMATION_HPP
