///
/// BoltKinematics.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_BOLT_KINEMATICS_HPP
#define BRAKE_ASSEMBLY_BOLT_KINEMATICS_HPP

namespace brake_assembly::physics {

	/**
	 * @class BoltKinematics
	 * @brief Pure scalar kinematics of a right-handed screw, independent of graphics and input.
	 */
	class BoltKinematics {
	public:
		/**
		 * @brief Construct a stationary, fully inserted screw with configurable thread and motion parameters.
		 * @param threadPitch Axial travel per revolution, in the same units as maximumTravel.
		 * @param maximumTravel Positive outward travel from the mounted position.
		 * @param turnsPerSecond Positive rotational speed in revolutions per second.
		 * @throws std::invalid_argument If parameters are non-finite, nonpositive or produce unsupported motion values.
		 */
		BoltKinematics(double threadPitch, double maximumTravel, double turnsPerSecond);

		/**
		 * @brief Destroy the screw model.
		 */
		virtual ~BoltKinematics();

		/**
		 * @brief Move towards the fully inserted position without resetting the current motion.
		 */
		void screwIn(void);

		/**
		 * @brief Move towards maximum withdrawal without resetting the current motion.
		 */
		void screwOut(void);

		/**
		 * @brief Reverse the target, starting withdrawal when initially mounted.
		 */
		void toggle(void);

		/**
		 * @brief Advance motion by elapsed time, stopping exactly at the selected endpoint.
		 * @param elapsedSeconds Finite, nonnegative elapsed time in seconds.
		 * @throws std::invalid_argument If elapsed time is negative or non-finite.
		 */
		void update(double elapsedSeconds);

		/**
		 * @brief Get outward travel relative to the mounted position.
		 * @return Axial offset in the configured distance units.
		 */
		double getAxialOffset(void) const;

		/**
		 * @brief Get the total rotation coupled to axial travel by the thread pitch.
		 * Positive rotation is counterclockwise when viewed from the screw head along the shaft.
		 * @return Rotation in radians relative to the mounted orientation.
		 */
		double getRotationRadians(void) const;

		/**
		 * @brief Check whether the screw has not yet reached its target.
		 * @return True while moving towards either endpoint.
		 */
		bool isMoving(void) const;

		/**
		 * @brief Get axial travel per revolution.
		 * @return Configured thread pitch.
		 */
		double getThreadPitch(void) const;

		/**
		 * @brief Get the maximum outward travel.
		 * @return Configured withdrawal limit.
		 */
		double getMaximumTravel(void) const;

		/**
		 * @brief Get rotational speed.
		 * @return Configured revolutions per second.
		 */
		double getTurnsPerSecond(void) const;

	private:
		/// Axial displacement per complete revolution.
		double threadPitch_;
		/// Maximum outward displacement from the mounted position.
		double maximumTravel_;
		/// Rotational speed in revolutions per second.
		double turnsPerSecond_;
		/// Current outward displacement; rotation is derived from this value.
		double axialOffset_;
		/// Target displacement, either zero or maximumTravel_.
		double targetOffset_;
	};
}

#endif // BRAKE_ASSEMBLY_BOLT_KINEMATICS_HPP
