///
/// MyBoltKinematics.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_MY_BOLT_KINEMATICS_HPP
#define BRAKE_ASSEMBLY_MY_BOLT_KINEMATICS_HPP

#include "physics/BoltKinematics.hpp"

namespace brake_assembly {

	/**
	 * @class MyBoltKinematics
	 * @brief Screw model for assets/meshes/bolt.obj.
	 */
	class MyBoltKinematics : public physics::BoltKinematics {
	public:
		/**
		 * @brief Initialize the model with the assembly parameters.
		 */
		// Mesh: 2 mm pitch and 23.9 mm under-head length; allow 5 mm clearance.
		MyBoltKinematics(void)
			: physics::BoltKinematics(0.002, 0.0239 + 0.005, 4.0) {}
	};
}

#endif // BRAKE_ASSEMBLY_MY_BOLT_KINEMATICS_HPP
