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
	 * @brief Rotor inertia approximating disk.obj as a homogeneous gray-cast-iron annulus.
	 * Small perforations, chamfers, hub and bolts are excluded from this approximation.
	 */
	class BrakeDiskDynamics : public RigidRotorDynamics {
	public:
		/**
		 * @brief Calculate disk inertia from fixed material and geometry parameters and start at rest.
		 */
		BrakeDiskDynamics(void);

		/**
		 * @brief Get the approximate annular disk mass.
		 * @return Mass in kilograms.
		 */
		double getMass(void) const;

		/**
		 * @brief Get the assumed gray-cast-iron density.
		 * @return Density in kg/m³.
		 */
		double getDensity(void) const;

		/**
		 * @brief Get the nominal outer radius of disk.obj.
		 * @return Outer radius in meters.
		 */
		double getOuterRadius(void) const;

		/**
		 * @brief Get the nominal central bore radius of disk.obj.
		 * @return Inner radius in meters.
		 */
		double getInnerRadius(void) const;

		/**
		 * @brief Get the thickness of disk.obj.
		 * @return Thickness in meters.
		 */
		double getThickness(void) const;

	private:
		/// Approximate gray-cast-iron density in kg/m³ (Dura-Bar reference: 0.260 lb/in³).
		static constexpr double density_ = 7200.0;
		/// Nominal disk outer radius, measured from disk.obj, in meters.
		static constexpr double outerRadius_ = 0.15;
		/// Nominal central bore radius, measured from disk.obj, in meters.
		static constexpr double innerRadius_ = 0.03;
		/// Disk thickness, measured from disk.obj, in meters.
		static constexpr double thickness_ = 0.012;

		/**
		 * @brief Calculate density times the volume of the homogeneous annulus.
		 * @return Approximate mass in kilograms.
		 */
		static double calculateMass(void);

		/**
		 * @brief Calculate axial inertia as half the mass times the sum of squared radii.
		 * @return Approximate moment of inertia in kg m².
		 */
		static double calculateMomentOfInertia(void);
	};
}

#endif // BRAKE_ASSEMBLY_BRAKE_DISK_DYNAMICS_HPP
