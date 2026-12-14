///
/// Material.cpp
/// Carlos Tojal (c) 2026
///

#include "Material.hpp"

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
