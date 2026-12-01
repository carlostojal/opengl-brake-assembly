///
/// CP5119BrakeCaliperDynamics.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_CP5119_BRAKE_CALIPER_DYNAMICS_HPP
#define BRAKE_ASSEMBLY_CP5119_BRAKE_CALIPER_DYNAMICS_HPP

#include "physics/BrakeCaliperDynamics.hpp"

namespace brake_assembly {

	/**
	 * @class CP5119BrakeCaliperDynamics
	 * @brief AP Racing CP5119 hydraulic configuration with the assembly contact radius.
	 */
	class CP5119BrakeCaliperDynamics : public physics::BrakeCaliperDynamics {
	public:
		/**
		 * @brief Initialize the CP5119 model with two opposed 44.5 mm pistons.
		 * Full-application pressure is 1000 psi, using Wilwood's hard-stop example.
		 * Pad friction is 0.41, the Ferodo DS2500 average.
		 * Effective contact radius is 136 mm, estimated from the assembly mesh.
		 * @see https://catalogue.apracing.com/19/
		 * @see https://shop.wilwood.com/blogs/news/how-does-a-proportioning-valve-work
		 * @see https://www.ferodoracing.com/products/car-racing/brake-pads/DS2500
		 */
		CP5119BrakeCaliperDynamics(void)
			: physics::BrakeCaliperDynamics(0.41, 0.136, 1000.0 * 6894.757293168, 0.0445, 2) {}
	};
}

#endif // BRAKE_ASSEMBLY_CP5119_BRAKE_CALIPER_DYNAMICS_HPP
