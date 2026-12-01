///
/// MyBrakeDiskDynamics.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_MY_BRAKE_DISK_DYNAMICS_HPP
#define BRAKE_ASSEMBLY_MY_BRAKE_DISK_DYNAMICS_HPP

#include "physics/BrakeDiskDynamics.hpp"

namespace brake_assembly {

	/**
	 * @class MyBrakeDiskDynamics
	 * @brief Cast-iron disk model for assets/meshes/disk.obj.
	 */
	class MyBrakeDiskDynamics : public physics::BrakeDiskDynamics {
	public:
		/**
		 * @brief Initialize the model with the assembly parameters.
		 */
		// Mesh: 150 mm outer radius, 30 mm bore radius, 12 mm thickness.
		// Gray cast iron: approximately 7200 kg/m³; perforations are ignored.
		MyBrakeDiskDynamics(void)
			: physics::BrakeDiskDynamics(7200.0, 0.15, 0.03, 0.012) {}
	};
}

#endif // BRAKE_ASSEMBLY_MY_BRAKE_DISK_DYNAMICS_HPP
