///
/// BrakeDiskDynamics.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_BRAKE_DISK_DYNAMICS_HPP
#define BRAKE_ASSEMBLY_BRAKE_DISK_DYNAMICS_HPP

#include "RigidRotorDynamics.hpp"

namespace brake_assembly::physics {

	/**
	 * @class BrakeDiskDynamics
	 * @brief Axial rotation of a homogeneous annular disk.
	 */
	class BrakeDiskDynamics : public RigidRotorDynamics {
	public:
		/**
		 * @brief Calculate disk inertia from material and geometry parameters and start at rest.
		 * @param density Material density in kg/m³.
		 * @param outerRadius Outer radius in meters, greater than the inner radius.
		 * @param innerRadius Nonnegative bore radius in meters.
		 * @param thickness Disk thickness in meters.
		 * @throws std::invalid_argument If the parameters do not define a finite, positive inertia.
		 */
		BrakeDiskDynamics(double density, double outerRadius, double innerRadius, double thickness);

		/**
		 * @brief Get the approximate annular disk mass.
		 * @return Mass in kilograms.
		 */
		double getMass(void) const;

		/**
		 * @brief Get the material density.
		 * @return Density in kg/m³.
		 */
		double getDensity(void) const;

		/**
		 * @brief Get the outer radius.
		 * @return Outer radius in meters.
		 */
		double getOuterRadius(void) const;

		/**
		 * @brief Get the central bore radius.
		 * @return Inner radius in meters.
		 */
		double getInnerRadius(void) const;

		/**
		 * @brief Get the disk thickness.
		 * @return Thickness in meters.
		 */
		double getThickness(void) const;

	private:
		/// Material density in kg/m³.
		double density_;
		/// Outer radius in meters.
		double outerRadius_;
		/// Bore radius in meters.
		double innerRadius_;
		/// Thickness in meters.
		double thickness_;

		/**
		 * @brief Calculate annular mass and validate material and geometry parameters.
		 * @param density Density in kg/m³.
		 * @param outerRadius Outer radius in meters.
		 * @param innerRadius Bore radius in meters.
		 * @param thickness Thickness in meters.
		 * @return Mass in kilograms.
		 * @throws std::invalid_argument If mass or geometry is invalid.
		 */
		static double calculateMass(double density, double outerRadius, double innerRadius, double thickness);

		/**
		 * @brief Calculate inertia about the disk axis.
		 * @param density Density in kg/m³.
		 * @param outerRadius Outer radius in meters.
		 * @param innerRadius Bore radius in meters.
		 * @param thickness Thickness in meters.
		 * @return Moment of inertia in kg m².
		 * @throws std::invalid_argument If mass or geometry is invalid.
		 */
		static double calculateMomentOfInertia(double density, double outerRadius,
			double innerRadius, double thickness);
	};
}

#endif // BRAKE_ASSEMBLY_BRAKE_DISK_DYNAMICS_HPP
