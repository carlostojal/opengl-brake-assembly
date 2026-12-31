///
/// BrakeDiskMaterial.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_BRAKE_DISK_MATERIAL_HPP
#define BRAKE_ASSEMBLY_BRAKE_DISK_MATERIAL_HPP

#include "graphics/Material.hpp"
#include "graphics/ITextureLoader.hpp"

namespace brake_assembly {

	/**
	 * @class BrakeDiskMaterial
	 * @brief Machined cast iron with the baked normal map of the brake disk.
	 */
	class BrakeDiskMaterial : public graphics::Material {
	public:
		/**
		 * @brief Construct the finish and load assets/textures/disk_normal.png.
		 * A current OpenGL context and initialized GLEW are required.
		 * @param textureLoader Image loader, used only during construction.
		 * @throws std::runtime_error If the PNG cannot be loaded.
		 */
		explicit BrakeDiskMaterial(const graphics::ITextureLoader& textureLoader)
			: graphics::Material(glm::vec3(0.60f, 0.65f, 0.70f), glm::vec3(0.75f), 96.0f, 0.12f) {
			this->setNormalMode(graphics::NormalMode::NormalMap);
			this->setTexture({
				textureLoader.load("assets/textures/disk_normal.png"),
				std::make_shared<graphics::Sampler>(GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR, GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE),
				"NormalMap", 0});
		}
	};
}

#endif // BRAKE_ASSEMBLY_BRAKE_DISK_MATERIAL_HPP
