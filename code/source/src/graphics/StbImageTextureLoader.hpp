///
/// StbImageTextureLoader.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_STB_IMAGE_TEXTURE_LOADER_HPP
#define BRAKE_ASSEMBLY_STB_IMAGE_TEXTURE_LOADER_HPP

#include "ITextureLoader.hpp"

namespace brake_assembly::graphics {

	/**
	 * @class StbImageTextureLoader
	 * @brief Loads PNG textures using stb_image without exposing stb types.
	 */
	class StbImageTextureLoader : public ITextureLoader {
	public:
		/**
		 * @brief Decode a PNG and upload linear RGBA8 data, flipping rows for OpenGL UV coordinates.
		 * No gamma conversion is applied, making this suitable for normal maps.
		 * @param path PNG file path.
		 * @return Shared ownership of the uploaded texture.
		 * @throws std::runtime_error If reading, decoding or uploading the image fails.
		 * @throws std::invalid_argument If the image dimensions exceed OpenGL limits.
		 * @throws std::logic_error If no OpenGL context is current.
		 */
		std::shared_ptr<Texture> load(const std::string& path) const override;
	};
}

#endif // BRAKE_ASSEMBLY_STB_IMAGE_TEXTURE_LOADER_HPP
