///
/// BrakeCaliperDynamics.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_BRAKE_CALIPER_DYNAMICS_HPP
#define BRAKE_ASSEMBLY_BRAKE_CALIPER_DYNAMICS_HPP

namespace brake_assembly::physics {

	/**
	 * @class BrakeCaliperDynamics
	 * @brief Two-pad Coulomb friction brake, independent of graphics and input.
	 * Pressure is assumed uniform and friction constant; temperature and wear are excluded.
	 */
	class BrakeCaliperDynamics {
	public:
		/**
		 * @brief Construct a released brake with equally sized, opposed pistons.
		 * @param frictionCoefficient Nonnegative friction coefficient.
		 * @param contactRadius Effective contact radius in meters.
		 * @param pistonDiameter Piston diameter in meters.
		 * @param pistonCount Total piston count, positive and even.
		 * @throws std::invalid_argument If the parameters do not define a finite brake model.
		 */
		BrakeCaliperDynamics(double frictionCoefficient, double contactRadius,
			double pistonDiameter, unsigned int pistonCount);

		/**
		 * @brief Destroy the caliper model.
		 */
		virtual ~BrakeCaliperDynamics();

		/**
		 * @brief Apply the specified hydraulic pressure to the pistons.
		 * @param pressure Finite, nonnegative hydraulic pressure in pascals.
		 * @throws std::invalid_argument If pressure is negative, non-finite or produces non-finite force or torque.
		 */
		void engage(double pressure);

		/**
		 * @brief Release the brake by setting hydraulic pressure to zero.
		 */
		void release(void);

		/**
		 * @brief Get the applied hydraulic pressure.
		 * @return Pressure in pascals.
		 */
		double getPressure(void) const;

		/**
		 * @brief Check whether hydraulic pressure is applied.
		 * @return True while the brake is engaged.
		 */
		bool isEngaged(void) const;

		/**
		 * @brief Get the current normal force on each individual pad.
		 * @return Force per pad in newtons, or zero when released.
		 */
		double getNormalForce(void) const;

		/**
		 * @brief Get the available braking torque magnitude from both pads.
		 * The rotor applies this torque against its motion.
		 * @return Nonnegative torque in N m, calculated as 2 * friction * force per pad * radius.
		 */
		double getBrakingTorque(void) const;

		/**
		 * @brief Get the pad friction coefficient.
		 * @return Dimensionless coefficient.
		 */
		double getFrictionCoefficient(void) const;

		/**
		 * @brief Get the effective contact radius.
		 * @return Effective contact radius in meters.
		 */
		double getContactRadius(void) const;

		/**
		 * @brief Get the reference diameter shared by all pistons.
		 * @return Piston diameter in meters.
		 */
		double getPistonDiameter(void) const;

		/**
		 * @brief Get the total number of opposed pistons, equally distributed between the two pads.
		 * @return Total piston count in the caliper.
		 */
		unsigned int getPistonCount(void) const;

	private:
		/// Pad friction coefficient.
		double frictionCoefficient_;
		/// Effective contact radius in meters.
		double contactRadius_;
		/// Piston diameter in meters.
		double pistonDiameter_;
		/// Total pistons, equally divided between the two pads.
		unsigned int pistonCount_;
		/// Applied hydraulic pressure in pascals.
		double pressure_;

		/**
		 * @brief Calculate force per pad from the supplied pressure and piston area.
		 * @param pressure Hydraulic pressure in pascals.
		 * @return Normal force per pad in newtons.
		 */
		double calculateNormalForce(double pressure) const;
	};
}

#endif // BRAKE_ASSEMBLY_BRAKE_CALIPER_DYNAMICS_HPP
