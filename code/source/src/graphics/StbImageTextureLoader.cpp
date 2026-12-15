///
/// StbImageTextureLoader.cpp
/// Carlos Tojal (c) 2026
///

#include "StbImageTextureLoader.hpp"

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_HDR
#define STBI_NO_LINEAR
#include <stb_image.h>

#include <algorithm>
#include <stdexcept>

using namespace brake_assembly::graphics;

std::shared_ptr<Texture> StbImageTextureLoader::load(const std::string& path) const {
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
