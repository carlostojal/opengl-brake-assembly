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

void RigidRotorDynamics::update(double elapsedSeconds, double netTorque, double brakingTorque) {
	if(!std::isfinite(elapsedSeconds) || elapsedSeconds < 0.0 || !std::isfinite(netTorque) ||
		!std::isfinite(brakingTorque) || brakingTorque < 0.0) {
		throw std::invalid_argument("Time and braking torque must be finite and nonnegative; net torque must be finite.");
	}
	if(elapsedSeconds == 0.0) {
		return;
	}
	double remainingSeconds = elapsedSeconds;
	double velocity = this->angularVelocity_;
	double position = this->angularPosition_;
	double torque = netTorque;
	if(brakingTorque > 0.0) {
		if(velocity != 0.0) {
			torque -= std::copysign(brakingTorque, velocity);
			const double acceleration = torque / this->momentOfInertia_;
			if((velocity > 0.0 && acceleration < 0.0) || (velocity < 0.0 && acceleration > 0.0)) {
				const double stoppingSeconds = std::abs(velocity) / std::abs(acceleration);
				if(stoppingSeconds <= remainingSeconds) {
					position += 0.5 * velocity * stoppingSeconds;
					velocity = 0.0;
					remainingSeconds -= stoppingSeconds;
				}
			}
		}
		if(velocity == 0.0) {
			torque = std::abs(netTorque) <= brakingTorque ? 0.0 :
				netTorque - std::copysign(brakingTorque, netTorque);
		}
	}
	const double deltaVelocity = (torque / this->momentOfInertia_) * remainingSeconds;
	position += (velocity + 0.5 * deltaVelocity) * remainingSeconds;
	velocity += deltaVelocity;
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
