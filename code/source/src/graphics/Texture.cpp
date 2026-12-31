///
/// Texture.cpp
/// Carlos Tojal (c) 2026
///

#include "Texture.hpp"

#include <limits>
#include <stdexcept>

using namespace brake_assembly::graphics;

Texture::Texture(int width, int height, const std::vector<std::uint8_t>& rgba) : id_(0) {
	if(width <= 0 || height <= 0 ||
		static_cast<std::size_t>(width) > std::numeric_limits<std::size_t>::max() /
			static_cast<std::size_t>(height) / 4 ||
		rgba.size() != static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * 4) {
		throw std::invalid_argument("Texture requires positive dimensions and four bytes per pixel.");
	}

	glGenTextures(1, &this->id_);
	glBindTexture(GL_TEXTURE_2D, this->id_);
	// target, mipmap level 0, gpu storage format (8-bit rgba), width, height, border (must be 0),
	// layout and type of the source pixels (rgba bytes), pointer to the source pixels
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0,
		GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
	// build the halved levels (mipmaps) from level 0
	glGenerateMipmap(GL_TEXTURE_2D);
	// minification: bilinear in the two closest mipmap levels, blended (trilinear)
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	// magnification: bilinear on level 0
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	// repeat the texture for u and v outside [0, 1]
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	const GLenum error = glGetError();
	glBindTexture(GL_TEXTURE_2D, 0);
	if(error != GL_NO_ERROR || !this->id_) {
		glDeleteTextures(1, &this->id_);
		throw std::runtime_error("Failed to upload texture to OpenGL.");
	}
}

Texture::~Texture() {
	glDeleteTextures(1, &this->id_);
}

GLuint Texture::getID(void) const {
	return this->id_;
}
