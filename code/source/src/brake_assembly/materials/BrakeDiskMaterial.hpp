///
/// BrakeDiskMaterial.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_BRAKE_DISK_MATERIAL_HPP
#define BRAKE_ASSEMBLY_BRAKE_DISK_MATERIAL_HPP

#include "graphics/Material.hpp"
#include "graphics/Shader.hpp"

namespace brake_assembly {

	/**
	 * @class BrakeDiskMaterial
	 * @brief Machined cast iron with procedural grooves used by the brake disk.
	 */
	class BrakeDiskMaterial : public graphics::Material {
	public:
		/**
		 * @brief Construct the material with its surface properties.
		 */
		BrakeDiskMaterial(void)
			: graphics::Material(glm::vec3(0.60f, 0.65f, 0.70f), glm::vec3(0.75f), 96.0f, 0.12f) {}

		/**
		 * @brief Select procedural disk normals and upload the machining parameters.
		 * Ignore shaders without GrooveFrequency, such as Gooch and unlit shading.
		 * @param shader Active shader program.
		 */
		void configureShader(const graphics::Shader& shader) const override {
			if(!shader.hasUniform("GrooveFrequency")) {
				return;
			}
			shader.setInt("material.normalMode", proceduralNormalMode_);

			// Artistic settings for readable grooves at the default camera distance.
			shader.setFloat("GrooveFrequency", 250.0f); // 4 mm between rings.
			// 0.15 mm peak-to-valley.
			shader.setFloat("GrooveDepth", 0.00015f);
			shader.setFloat("GrooveNormalStrength", 0.80f);
		}

	private:
		/// Shader-specific normal mode, kept outside the generic graphics::NormalMode enum.
		static constexpr int proceduralNormalMode_ = 2;
	};
}

#endif // BRAKE_ASSEMBLY_BRAKE_DISK_MATERIAL_HPP
