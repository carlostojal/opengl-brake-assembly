///
/// RigidRotorDynamics.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_RIGID_ROTOR_DYNAMICS_HPP
#define BRAKE_ASSEMBLY_RIGID_ROTOR_DYNAMICS_HPP

namespace brake_assembly::physics {

	/**
	 * @class RigidRotorDynamics
	 * @brief Scalar rigid-body rotation about a fixed axis, independent of graphics and input.
	 */
	class RigidRotorDynamics {
	public:
		/**
		 * @brief Construct a rotor at rest with zero angular position.
		 * @param momentOfInertia Finite, positive axial moment of inertia in kg m².
		 */
		explicit RigidRotorDynamics(double momentOfInertia);

		/**
		 * @brief Destroy a rotor through the dynamics base class.
		 */
		virtual ~RigidRotorDynamics();

		/**
		 * @brief Integrate angular position and velocity under constant braking torque.
		 * Braking opposes motion and stops at zero angular velocity.
		 * A stop within the interval is integrated at its actual time, without braking-induced reversal.
		 * @param elapsedSeconds Finite, nonnegative elapsed time in seconds.
		 * @param brakingTorque Finite, nonnegative resisting torque magnitude in N m. Defaults to zero.
		 */
		void update(double elapsedSeconds, double brakingTorque = 0.0);

		/**
		 * @brief Change angular velocity instantaneously by impulse divided by inertia.
		 * Angular position is unchanged. Signed impulses may accelerate, slow or reverse rotation.
		 * @param impulse Finite signed angular impulse in N m s.
		 */
		void applyAngularImpulse(double impulse);

		/**
		 * @brief Get the axial moment of inertia.
		 * @return Moment of inertia in kg m².
		 */
		double getMomentOfInertia(void) const;

		/**
		 * @brief Get signed angular velocity.
		 * @return Angular velocity in radians per second.
		 */
		double getAngularVelocity(void) const;

		/**
		 * @brief Get accumulated angular position without wrapping complete revolutions.
		 * @return Angular position in radians.
		 */
		double getAngularPosition(void) const;

	private:
		/// Fixed axial moment of inertia in kg m².
		double momentOfInertia_;
		/// Signed rotational speed in radians per second.
		double angularVelocity_;
		/// Accumulated angular displacement in radians.
		double angularPosition_;
	};
}

#endif // BRAKE_ASSEMBLY_RIGID_ROTOR_DYNAMICS_HPP
