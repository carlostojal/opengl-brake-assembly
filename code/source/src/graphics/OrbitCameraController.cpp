///
/// OrbitCameraController.cpp
/// Carlos Tojal (c) 2026
///

#include "OrbitCameraController.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace brake_assembly::graphics;

OrbitCameraController::OrbitCameraController(const std::shared_ptr<Camera>& camera,
	const glm::vec3& target, float minimumDistance, float maximumDistance)
	: camera_(camera), target_(0.0f), minimumDistance_(minimumDistance), maximumDistance_(maximumDistance) {
	if(!this->camera_ || !std::isfinite(minimumDistance) || !std::isfinite(maximumDistance) ||
		minimumDistance <= 0.0f || maximumDistance <= minimumDistance) {
		throw std::invalid_argument("Orbit controller requires a camera and finite, positive zoom limits.");
	}
	this->setTarget(target);
}

const std::shared_ptr<Camera>& OrbitCameraController::getCamera(void) const {
	return this->camera_;
}

void OrbitCameraController::setTarget(const glm::vec3& target) {
	this->camera_->lookAt(target);
	this->target_ = target;
}

const glm::vec3& OrbitCameraController::getTarget(void) const {
	return this->target_;
}

void OrbitCameraController::orbit(float yawDelta, float pitchDelta) {
	if(!std::isfinite(yawDelta) || !std::isfinite(pitchDelta)) {
		throw std::invalid_argument("Orbit angles must be finite.");
	}
	const glm::vec3 offset = this->camera_->getPosition() - this->target_;
	const float distance = glm::length(offset);
	if(!std::isfinite(distance) || distance <= 0.0f) {
		throw std::invalid_argument("Camera must be separated from the orbital target.");
	}
	const glm::quat yaw = glm::angleAxis(glm::radians(std::remainder(yawDelta, 360.0f)),
		glm::vec3(0.0f, 1.0f, 0.0f));
	const glm::quat pitch = glm::angleAxis(glm::radians(std::remainder(-pitchDelta, 360.0f)),
		glm::vec3(1.0f, 0.0f, 0.0f));
	// Left multiplication rotates around world Y; right multiplication around camera-local X.
	const glm::quat orientation = glm::normalize(yaw * this->camera_->getOrientation() * pitch);
	this->camera_->setOrientation(orientation);
	this->camera_->setPosition(this->target_ + orientation * glm::vec3(0.0f, 0.0f, distance));
}

void OrbitCameraController::zoom(float amount) {
	if(!std::isfinite(amount)) {
		throw std::invalid_argument("Zoom amount must be finite.");
	}
	const float fieldHeightFactor = 2.0f * std::tan(glm::radians(this->camera_->getPerspectiveFovDegrees()) * 0.5f);
	const glm::vec3 offset = this->camera_->getPosition() - this->target_;
	const float actualDistance = glm::length(offset);
	if(!std::isfinite(actualDistance) || actualDistance <= 0.0f) {
		throw std::invalid_argument("Camera must be separated from the orbital target.");
	}
	const bool perspective = this->camera_->getProjectionType() == ProjectionType::Perspective;
	const float distance = perspective ? actualDistance : this->camera_->getOrthographicSize() / fieldHeightFactor;
	// Logarithmic clamping also handles arbitrarily large wheel deltas without exponential overflow.
	const float newDistance = std::exp(std::clamp(std::log(distance) - amount,
		std::log(this->minimumDistance_), std::log(this->maximumDistance_)));
	if(perspective) {
		this->camera_->setPosition(this->target_ + offset * (newDistance / actualDistance));
	} else {
		this->camera_->setOrthographicSize(newDistance * fieldHeightFactor);
	}
}

void OrbitCameraController::setProjectionType(ProjectionType type) {
	this->camera_->switchProjection(type, this->target_);
}
