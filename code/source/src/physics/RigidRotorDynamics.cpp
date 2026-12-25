///
/// RigidRotorDynamics.cpp
/// Carlos Tojal (c) 2026
///

#include "RigidRotorDynamics.hpp"

#include <algorithm>
#include <cmath>

using namespace brake_assembly::physics;

RigidRotorDynamics::RigidRotorDynamics(double momentOfInertia)
	: momentOfInertia_(momentOfInertia), angularVelocity_(0.0), angularPosition_(0.0) {}

RigidRotorDynamics::~RigidRotorDynamics() = default;

void RigidRotorDynamics::update(double elapsedSeconds, double brakingTorque) {
	if(this->angularVelocity_ == 0.0) {
		return;
	}
	if(brakingTorque == 0.0) {
		this->angularPosition_ += this->angularVelocity_ * elapsedSeconds;
		return;
	}
	const double speed = std::abs(this->angularVelocity_);
	const double direction = std::copysign(1.0, this->angularVelocity_);
	const double deceleration = brakingTorque / this->momentOfInertia_;
	// integrate only up to the stop so braking cannot reverse the rotor.
	const double stoppingTime = speed / deceleration;
	const double dt = std::min(elapsedSeconds, stoppingTime);
	const double newSpeed = elapsedSeconds >= stoppingTime ? 0.0 : speed - deceleration * dt;
	this->angularPosition_ += direction * 0.5 * (speed + newSpeed) * dt;
	this->angularVelocity_ = direction * newSpeed;
}

void RigidRotorDynamics::applyAngularImpulse(double impulse) {
	this->angularVelocity_ += impulse / this->momentOfInertia_;
}

double RigidRotorDynamics::getMomentOfInertia(void) const {
	return this->momentOfInertia_;
}

double RigidRotorDynamics::getAngularVelocity(void) const {
	return this->angularVelocity_;
}

double RigidRotorDynamics::getAngularPosition(void) const {
	return this->angularPosition_;
}
