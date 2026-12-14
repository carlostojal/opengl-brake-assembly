///
/// Light.cpp
/// Carlos Tojal (c) 2026
///

#include "Light.hpp"

#include <cmath>
#include <stdexcept>

using namespace brake_assembly::graphics;

Light::Light(const glm::vec3& direction, const glm::vec3& color, float intensity) {
	this->setDirection(direction);
	this->setColor(color);
	this->setIntensity(intensity);
}

const glm::vec3& Light::getDirection(void) const {
	return this->direction_;
}

void Light::setDirection(const glm::vec3& direction) {
	const float length = glm::length(direction);
	if(!std::isfinite(length) || length <= 0.0f) {
		throw std::invalid_argument("Light direction must be a finite, nonzero vector.");
	}
	this->direction_ = glm::normalize(direction);
}

const glm::vec3& Light::getColor(void) const {
	return this->color_;
}

void Light::setColor(const glm::vec3& color) {
	for(int i = 0; i < 3; ++i) {
		if(!std::isfinite(color[i]) || color[i] < 0.0f || color[i] > 1.0f) {
			throw std::invalid_argument("Light color must contain finite values in [0, 1].");
		}
	}
	this->color_ = color;
}

float Light::getIntensity(void) const {
	return this->intensity_;
}

void Light::setIntensity(float intensity) {
	if(!std::isfinite(intensity) || intensity < 0.0f) {
		throw std::invalid_argument("Light intensity must be finite and nonnegative.");
	}
	this->intensity_ = intensity;
}
