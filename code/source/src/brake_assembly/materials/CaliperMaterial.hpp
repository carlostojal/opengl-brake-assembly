///
/// CaliperMaterial.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_CALIPER_MATERIAL_HPP
#define BRAKE_ASSEMBLY_CALIPER_MATERIAL_HPP

#include "graphics/Material.hpp"
#include "graphics/ITextureLoader.hpp"

namespace brake_assembly {

	/**
	 * @class CaliperMaterial
	 * @brief Red painted metal with the baked normal map of the caliper.
	 */
	class CaliperMaterial : public graphics::Material {
	public:
		/**
		 * @brief Construct the painted finish and load assets/textures/caliper_normal.png.
		 * A current OpenGL context and initialized GLEW are required.
		 * @param textureLoader Image loader, used only during construction.
		 * @throws std::runtime_error If the PNG cannot be loaded.
		 */
		explicit CaliperMaterial(const graphics::ITextureLoader& textureLoader)
			: graphics::Material(glm::vec3(0.65f, 0.015f, 0.020f), glm::vec3(0.35f), 64.0f, 0.12f) {
			this->setNormalMode(graphics::NormalMode::NormalMap);
			this->setTexture({
				textureLoader.load("assets/textures/caliper_normal.png"),
				std::make_shared<graphics::Sampler>(GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR, GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE),
				"NormalMap", 0});
		}
	};
}

#endif // BRAKE_ASSEMBLY_CALIPER_MATERIAL_HPP
