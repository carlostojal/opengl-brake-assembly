///
/// ITextureLoader.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_I_TEXTURE_LOADER_HPP
#define BRAKE_ASSEMBLY_I_TEXTURE_LOADER_HPP

#include "Texture.hpp"

#include <memory>
#include <string>

namespace brake_assembly::graphics {

	/**
	 * @class ITextureLoader
	 * @brief Abstract interface for loading a two-dimensional texture.
	 */
	class ITextureLoader {
	public:
		/**
		 * @brief Destroy a loader through the abstract interface.
		 */
		virtual ~ITextureLoader();

		/**
		 * @brief Load an image as linear RGBA8 data and upload it to the current OpenGL context.
		 * Rows must start at the bottom of the image, matching OpenGL UV coordinates.
		 * @param path Image file path.
		 * @return Shared ownership of the uploaded texture.
		 * @throws std::runtime_error If reading, decoding or uploading the image fails.
		 * @throws std::invalid_argument If the image dimensions exceed OpenGL limits.
		 * @throws std::logic_error If no OpenGL context is current.
		 */
		virtual std::shared_ptr<Texture> load(const std::string& path) const = 0;
	};
}

#endif // BRAKE_ASSEMBLY_I_TEXTURE_LOADER_HPP
