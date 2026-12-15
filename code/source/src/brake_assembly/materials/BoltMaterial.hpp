///
/// BoltMaterial.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_BOLT_MATERIAL_HPP
#define BRAKE_ASSEMBLY_BOLT_MATERIAL_HPP

#include "graphics/Material.hpp"

namespace brake_assembly {

	/**
	 * @class BoltMaterial
	 * @brief Polished steel finish shared by the mounting bolts.
	 */
	class BoltMaterial : public graphics::Material {
	public:
		/**
		 * @brief Construct the material with its surface properties.
		 */
		BoltMaterial(void)
			: graphics::Material(glm::vec3(0.72f, 0.77f, 0.82f), glm::vec3(0.95f), 128.0f, 0.10f) {}
	};
}

#endif // BRAKE_ASSEMBLY_BOLT_MATERIAL_HPP
