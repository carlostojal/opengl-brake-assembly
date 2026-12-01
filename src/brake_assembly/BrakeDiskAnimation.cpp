///
/// BrakeDiskAnimation.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeDiskAnimation.hpp"

#include <cmath>

using namespace brake_assembly;

BrakeDiskAnimation::BrakeDiskAnimation(graphics::SceneObject& object)
	: object_(&object), initialOrientation_(object.getRotation()) {}

void BrakeDiskAnimation::applyAngularImpulse(double impulse) {
	this->dynamics_.applyAngularImpulse(impulse);
}

void BrakeDiskAnimation::update(double elapsedSeconds, double netTorque, double brakingTorque) {
	const double previousAngle = this->dynamics_.getAngularPosition();
	this->dynamics_.update(elapsedSeconds, netTorque, brakingTorque);
	if(this->dynamics_.getAngularPosition() == previousAngle) {
		return;
	}
	const float angle = static_cast<float>(std::remainder(this->dynamics_.getAngularPosition(),
		2.0 * std::acos(-1.0)));
	this->object_->setRotationQuat(this->initialOrientation_ *
		glm::angleAxis(angle, glm::vec3(0.0f, 0.0f, 1.0f)));
}

const physics::BrakeDiskDynamics& BrakeDiskAnimation::getDynamics(void) const {
	return this->dynamics_;
}
