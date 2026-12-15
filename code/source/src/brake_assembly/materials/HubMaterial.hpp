///
/// HubMaterial.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_HUB_MATERIAL_HPP
#define BRAKE_ASSEMBLY_HUB_MATERIAL_HPP

#include "graphics/Material.hpp"

namespace brake_assembly {

	/**
	 * @class HubMaterial
	 * @brief Dark steel finish used by the hub.
	 */
	class HubMaterial : public graphics::Material {
	public:
		/**
		 * @brief Construct the material with its surface properties.
		 */
		HubMaterial(void)
			: graphics::Material(glm::vec3(0.055f, 0.070f, 0.085f), glm::vec3(0.45f), 24.0f, 0.12f) {}
	};
}

#endif // BRAKE_ASSEMBLY_HUB_MATERIAL_HPP
