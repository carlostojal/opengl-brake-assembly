///
/// BoltAnimation.cpp
/// Carlos Tojal (c) 2026
///

#include "BoltAnimation.hpp"

#include <cmath>

using namespace brake_assembly;

BoltAnimation::BoltAnimation(graphics::SceneObject& object, double threadPitch,
	double maximumTravel, double turnsPerSecond)
	: object_(&object), kinematics_(threadPitch, maximumTravel, turnsPerSecond),
	  mountedPosition_(object.getPosition()), mountedOrientation_(object.getRotation()) {}

void BoltAnimation::toggle(void) {
	this->kinematics_.toggle();
}

void BoltAnimation::update(double elapsedSeconds) {
	const bool moving = this->kinematics_.isMoving();
	this->kinematics_.update(elapsedSeconds);
	if(!moving) {
		return;
	}
	const float offset = static_cast<float>(this->kinematics_.getAxialOffset());
	const float angle = static_cast<float>(std::remainder(this->kinematics_.getRotationRadians(),
		2.0 * std::acos(-1.0)));
	this->object_->setPosition(this->mountedPosition_ +
		this->mountedOrientation_ * glm::vec3(0.0f, 0.0f, offset));
	this->object_->setRotationQuat(this->mountedOrientation_ *
		glm::angleAxis(angle, glm::vec3(0.0f, 0.0f, 1.0f)));
}

const physics::BoltKinematics& BoltAnimation::getKinematics(void) const {
	return this->kinematics_;
}
