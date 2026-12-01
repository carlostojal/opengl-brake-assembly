///
/// RigidRotorDynamics.cpp
/// Carlos Tojal (c) 2026
///

#include "RigidRotorDynamics.hpp"

#include <cmath>
#include <stdexcept>

using namespace brake_assembly::physics;

RigidRotorDynamics::RigidRotorDynamics(double momentOfInertia)
	: momentOfInertia_(momentOfInertia), angularVelocity_(0.0), angularPosition_(0.0) {
	if(!std::isfinite(momentOfInertia) || momentOfInertia <= 0.0) {
		throw std::invalid_argument("Rotor moment of inertia must be finite and positive.");
	}
}

RigidRotorDynamics::~RigidRotorDynamics() = default;

void RigidRotorDynamics::update(double elapsedSeconds, double netTorque) {
	if(!std::isfinite(elapsedSeconds) || elapsedSeconds < 0.0 || !std::isfinite(netTorque)) {
		throw std::invalid_argument("Elapsed time must be finite and nonnegative, and torque must be finite.");
	}
	if(elapsedSeconds == 0.0) {
		return;
	}
	const double deltaVelocity = (netTorque / this->momentOfInertia_) * elapsedSeconds;
	const double velocity = this->angularVelocity_ + deltaVelocity;
	const double position = this->angularPosition_ +
		(this->angularVelocity_ + 0.5 * deltaVelocity) * elapsedSeconds;
	if(!std::isfinite(velocity) || !std::isfinite(position)) {
		throw std::overflow_error("Rotor integration produced a non-finite state.");
	}
	this->angularVelocity_ = velocity;
	this->angularPosition_ = position;
}

void RigidRotorDynamics::applyAngularImpulse(double impulse) {
	if(!std::isfinite(impulse)) {
		throw std::invalid_argument("Angular impulse must be finite.");
	}
	const double velocity = this->angularVelocity_ + impulse / this->momentOfInertia_;
	if(!std::isfinite(velocity)) {
		throw std::overflow_error("Angular impulse produced a non-finite velocity.");
	}
	this->angularVelocity_ = velocity;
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
