///
/// Texture.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_TEXTURE_HPP
#define BRAKE_ASSEMBLY_TEXTURE_HPP

#include <GL/glew.h>
#include <cstdint>
#include <vector>

namespace brake_assembly::graphics {

	/**
	 * @class Texture
	 * @brief Owns a two-dimensional RGBA8 OpenGL texture uploaded from memory.
	 */
	class Texture {
	public:
		/**
		 * @brief Upload tightly packed RGBA pixels using the default OpenGL pixel-unpack settings.
		 * No pixel-unpack buffer may be bound. The texture is unbound after uploading.
		 * @param width Positive image width in pixels.
		 * @param height Positive image height in pixels.
		 * @param rgba Four bytes per pixel, with rows starting at the bottom of the image.
		 * @throws std::invalid_argument If dimensions or data size are invalid.
		 * @throws std::logic_error If no OpenGL context is current.
		 * @throws std::runtime_error If texture allocation fails.
		 */
		Texture(int width, int height, const std::vector<std::uint8_t>& rgba);

		/// Release the texture while the owning OpenGL context is current.
		~Texture();

		/// Disable copying and moving of owned resources; share textures using smart pointers.
		Texture(const Texture&) = delete;
		Texture& operator=(const Texture&) = delete;
		Texture(Texture&&) = delete;
		Texture& operator=(Texture&&) = delete;

		/**
		 * @brief Get the owned OpenGL texture identifier.
		 * @return Texture identifier.
		 */
		GLuint getID(void) const;

	private:
		/// Owned two-dimensional texture identifier.
		GLuint id_;
	};
}

#endif // BRAKE_ASSEMBLY_TEXTURE_HPP
