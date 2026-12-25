///
/// Light.cpp
/// Carlos Tojal (c) 2026
///

#include "Light.hpp"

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
	this->direction_ = glm::normalize(direction);
}

const glm::vec3& Light::getColor(void) const {
	return this->color_;
}

void Light::setColor(const glm::vec3& color) {
	this->color_ = color;
}

float Light::getIntensity(void) const {
	return this->intensity_;
}

void Light::setIntensity(float intensity) {
	this->intensity_ = intensity;
}
