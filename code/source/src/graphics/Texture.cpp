///
/// Texture.cpp
/// Carlos Tojal (c) 2026
///

#include "Texture.hpp"
#include <GLFW/glfw3.h>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#include <stb_image.h>

#include <algorithm>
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
	if(!glfwGetCurrentContext()) {
		throw std::logic_error("Texture upload requires a current OpenGL context.");
	}
	GLint maxSize = 0;
	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxSize);
	if(width > maxSize || height > maxSize) {
		throw std::invalid_argument("Texture dimensions exceed the OpenGL limit.");
	}

	glGenTextures(1, &this->id_);
	glBindTexture(GL_TEXTURE_2D, this->id_);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0,
		GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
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

std::shared_ptr<Texture> Texture::load(const std::string& path) {
	int width = 0;
	int height = 0;
	int channels = 0;
	const std::unique_ptr<stbi_uc, decltype(&stbi_image_free)> pixels(
		stbi_load(path.c_str(), &width, &height, &channels, STBI_rgb_alpha), stbi_image_free);
	if(!pixels) {
		throw std::runtime_error("Failed to load PNG '" + path + "': " + stbi_failure_reason());
	}
	const std::size_t rowBytes = static_cast<std::size_t>(width) * 4;
	std::vector<std::uint8_t> rgba(rowBytes * height);
	// PNG rows start at the top; OpenGL texture coordinates start at the bottom.
	for(int y = 0; y < height; ++y) {
		std::copy_n(pixels.get() + (height - 1 - y) * rowBytes, rowBytes,
			rgba.data() + y * rowBytes);
	}
	return std::make_shared<Texture>(width, height, rgba);
}
