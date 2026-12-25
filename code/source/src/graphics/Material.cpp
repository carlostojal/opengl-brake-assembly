///
/// Material.cpp
/// Carlos Tojal (c) 2026
///

#include "Material.hpp"
#include "Shader.hpp"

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
	this->baseColor_ = color;
}

const glm::vec3& Material::getSpecularColor(void) const {
	return this->specularColor_;
}

void Material::setSpecularColor(const glm::vec3& color) {
	this->specularColor_ = color;
}

float Material::getShininess(void) const {
	return this->shininess_;
}

void Material::setShininess(float shininess) {
	this->shininess_ = shininess;
}

float Material::getAmbientStrength(void) const {
	return this->ambientStrength_;
}

void Material::setAmbientStrength(float strength) {
	this->ambientStrength_ = strength;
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

void Material::bindTextures(const Shader& shader) const {
	if(this->textures_.empty()) {
		return;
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
	this->normalMode_ = mode;
}

NormalMode Material::getNormalMode(void) const {
	return this->normalMode_;
}

void Material::configureShader(const Shader&) const {}
