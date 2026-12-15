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

			// Turned grey cast iron reference: Dizdar et al. (2020), Table 1, GCI sample.
			// https://doi.org/10.3390/atmos11060621 (RSm = 210 um, Ra = 1.76 um).
			// Nominal spacing and roughness only; noise parameters are visual tuning.
			shader.setFloat("GrooveFrequency", 4800.0f); // About 0.208 mm between rings.
			shader.setFloat("GrooveDepth", 0.0000055f); // 5.5 micrometres peak-to-valley.
			shader.setFloat("SpacingVariation", 0.20f);
			shader.setFloat("SpacingNoiseScale", 1600.0f);
			shader.setFloat("DepthVariation", 0.35f);
			shader.setFloat("DepthNoiseScale", 2400.0f);
			shader.setFloat("AngularVariation", 0.12f);
			shader.setFloat("WearNoiseScale", 95.0f);
			shader.setFloat("GrooveSharpness", 1.0f);
			shader.setFloat("ContactInnerRadius", 0.085f);
			shader.setFloat("ContactOuterRadius", 0.148f);
			shader.setFloat("ContactEdgeWidth", 0.002f);
			shader.setFloat("NoiseSeed", 17.0f);
		}

	private:
		/// Shader-specific normal mode, kept outside the generic graphics::NormalMode enum.
		static constexpr int proceduralNormalMode_ = 2;
	};
}

#endif // BRAKE_ASSEMBLY_BRAKE_DISK_MATERIAL_HPP
