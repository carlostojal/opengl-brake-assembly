///
/// Material.cpp
/// Carlos Tojal (c) 2026
///

#include "Material.hpp"
#include "Shader.hpp"

#include <algorithm>

#include <cmath>
#include <stdexcept>

using namespace brake_assembly::graphics;

Material::Material(const glm::vec3& baseColor, const glm::vec3& specularColor,
	float shininess, float ambientStrength) {
	this->setBaseColor(baseColor);
	this->setSpecularColor(specularColor);
	this->setShininess(shininess);
	this->setAmbientStrength(ambientStrength);
}

const glm::vec3& Material::getBaseColor(void) const {
	return this->baseColor_;
}

void Material::setBaseColor(const glm::vec3& color) {
	if(!Material::isValidColor(color)) {
		throw std::invalid_argument("Material base color must contain finite values in [0, 1].");
	}
	this->baseColor_ = color;
}

const glm::vec3& Material::getSpecularColor(void) const {
	return this->specularColor_;
}

void Material::setSpecularColor(const glm::vec3& color) {
	if(!Material::isValidColor(color)) {
		throw std::invalid_argument("Material specular color must contain finite values in [0, 1].");
	}
	this->specularColor_ = color;
}

float Material::getShininess(void) const {
	return this->shininess_;
}

void Material::setShininess(float shininess) {
	if(!std::isfinite(shininess) || shininess <= 0.0f) {
		throw std::invalid_argument("Material shininess must be finite and positive.");
	}
	this->shininess_ = shininess;
}

float Material::getAmbientStrength(void) const {
	return this->ambientStrength_;
}

void Material::setAmbientStrength(float strength) {
	if(!std::isfinite(strength) || strength < 0.0f || strength > 1.0f) {
		throw std::invalid_argument("Material ambient strength must be finite and in [0, 1].");
	}
	this->ambientStrength_ = strength;
}

bool Material::isValidColor(const glm::vec3& color) {
	for(int i = 0; i < 3; ++i) {
		if(!std::isfinite(color[i]) || color[i] < 0.0f || color[i] > 1.0f) {
			return false;
		}
	}
	return true;
}

void Material::setTexture(const TextureBinding& binding) {
	if(!binding.texture || binding.uniformName.empty()) {
		throw std::invalid_argument("A texture binding requires a texture and uniform name.");
	}
	for(const TextureBinding& existing : this->textures_) {
		if(existing.uniformName != binding.uniformName && existing.unit == binding.unit) {
			throw std::invalid_argument("Material texture units must be unique.");
		}
	}
	for(TextureBinding& existing : this->textures_) {
		if(existing.uniformName == binding.uniformName) {
			existing = binding;
			return;
		}
	}
	this->textures_.push_back(binding);
}

void Material::removeTexture(const std::string& uniformName) {
	this->textures_.erase(std::remove_if(this->textures_.begin(), this->textures_.end(),
		[&uniformName](const TextureBinding& binding) {
			return binding.uniformName == uniformName;
		}), this->textures_.end());
}

const std::vector<TextureBinding>& Material::getTextureBindings(void) const {
	return this->textures_;
}

void Material::bindTextures(const Shader& shader) const {
	if(this->textures_.empty()) {
		return;
	}
	GLint maxUnits = 0;
	glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &maxUnits);
	// Validate all units before changing any bindings.
	for(const TextureBinding& binding : this->textures_) {
		if(binding.unit >= static_cast<GLuint>(maxUnits)) {
			throw std::invalid_argument("Texture unit exceeds the OpenGL limit.");
		}
	}
	for(const TextureBinding& binding : this->textures_) {
		glActiveTexture(GL_TEXTURE0 + binding.unit);
		glBindTexture(GL_TEXTURE_2D, binding.texture->getID());
		glBindSampler(binding.unit, binding.sampler ? binding.sampler->getID() : 0);
		shader.setInt(binding.uniformName, static_cast<int>(binding.unit));
	}
}

void Material::unbindTextures(void) const {
	for(const TextureBinding& binding : this->textures_) {
		glActiveTexture(GL_TEXTURE0 + binding.unit);
		glBindTexture(GL_TEXTURE_2D, 0);
		glBindSampler(binding.unit, 0);
	}
	glActiveTexture(GL_TEXTURE0);
}

void Material::setNormalMode(NormalMode mode) {
	if(mode != NormalMode::Mesh && mode != NormalMode::NormalMap) {
		throw std::invalid_argument("Invalid material normal mode.");
	}
	this->normalMode_ = mode;
}

NormalMode Material::getNormalMode(void) const {
	return this->normalMode_;
}

void Material::setNormalMapStrength(float strength) {
	if(!std::isfinite(strength) || strength < 0.0f) {
		throw std::invalid_argument("Normal map strength must be finite and nonnegative.");
	}
	this->normalMapStrength_ = strength;
}

float Material::getNormalMapStrength(void) const {
	return this->normalMapStrength_;
}

void Material::configureShader(const Shader&) const {}
