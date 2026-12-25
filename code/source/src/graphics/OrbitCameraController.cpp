///
/// OrbitCameraController.cpp
/// Carlos Tojal (c) 2026
///

#include "OrbitCameraController.hpp"

#include <algorithm>

using namespace brake_assembly::graphics;

OrbitCameraController::OrbitCameraController(const std::shared_ptr<Camera>& camera,
	const glm::vec3& target, float minimumDistance, float maximumDistance)
	: camera_(camera), target_(0.0f), minimumDistance_(minimumDistance), maximumDistance_(maximumDistance) {
	this->setTarget(target);
}

void OrbitCameraController::setTarget(const glm::vec3& target) {
	this->camera_->lookAt(target);
	this->target_ = target;
}

void OrbitCameraController::orbit(float yawDelta, float pitchDelta) {
	const glm::vec3 offset = this->camera_->getPosition() - this->target_;
	const float distance = glm::length(offset);
	const glm::quat yaw = glm::angleAxis(glm::radians(yawDelta),
		glm::vec3(0.0f, 1.0f, 0.0f));
	const glm::quat pitch = glm::angleAxis(glm::radians(-pitchDelta),
		glm::vec3(1.0f, 0.0f, 0.0f));
	// left multiplication uses world y; right multiplication uses camera-local x.
	const glm::quat orientation = glm::normalize(yaw * this->camera_->getOrientation() * pitch);
	this->camera_->setOrientation(orientation);
	this->camera_->setPosition(this->target_ + orientation * glm::vec3(0.0f, 0.0f, distance));
}

void OrbitCameraController::zoom(float amount) {
	if(this->camera_->getProjectionType() == ProjectionType::Orthographic) {
		// orthographic zoom changes the visible height, not camera position.
		const float size = std::clamp(this->camera_->getOrthographicSize() - amount,
			this->minimumDistance_, this->maximumDistance_);
		this->camera_->setOrthographicSize(size);
	} else {
		const glm::vec3 offset = this->camera_->getPosition() - this->target_;
		const float distance = std::clamp(glm::length(offset) - amount,
			this->minimumDistance_, this->maximumDistance_);
		this->camera_->setPosition(this->target_ + glm::normalize(offset) * distance);
	}
}
