///
/// BrakeCaliperDynamics.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeCaliperDynamics.hpp"

#include <cmath>
#include <stdexcept>

using namespace brake_assembly::physics;

BrakeCaliperDynamics::BrakeCaliperDynamics(double frictionCoefficient, double contactRadius,
	double pistonDiameter, unsigned int pistonCount)
	: frictionCoefficient_(frictionCoefficient), contactRadius_(contactRadius),
	  pistonDiameter_(pistonDiameter), pistonCount_(pistonCount),
	  pressure_(0.0) {
	if(!std::isfinite(frictionCoefficient) || frictionCoefficient < 0.0 ||
		!std::isfinite(contactRadius) || contactRadius <= 0.0 ||
		!std::isfinite(pistonDiameter) || pistonDiameter <= 0.0 ||
		pistonCount == 0 || pistonCount % 2 != 0 || !std::isfinite(this->calculateNormalForce(1.0)) ||
		this->calculateNormalForce(1.0) <= 0.0) {
		throw std::invalid_argument("Invalid caliper friction, geometry or hydraulic parameters.");
	}
}

BrakeCaliperDynamics::~BrakeCaliperDynamics() = default;

void BrakeCaliperDynamics::engage(double pressure) {
	if(!std::isfinite(pressure) || pressure < 0.0 ||
		!std::isfinite(this->calculateNormalForce(pressure)) ||
		!std::isfinite(2.0 * this->frictionCoefficient_ * this->calculateNormalForce(pressure) * this->contactRadius_)) {
		throw std::invalid_argument("Brake pressure must be nonnegative and produce finite force and torque.");
	}
	this->pressure_ = pressure;
}

void BrakeCaliperDynamics::release(void) {
	this->pressure_ = 0.0;
}

double BrakeCaliperDynamics::getPressure(void) const {
	return this->pressure_;
}

bool BrakeCaliperDynamics::isEngaged(void) const {
	return this->pressure_ > 0.0;
}

double BrakeCaliperDynamics::getNormalForce(void) const {
	return this->calculateNormalForce(this->pressure_);
}

double BrakeCaliperDynamics::getBrakingTorque(void) const {
	return 2.0 * this->frictionCoefficient_ * this->getNormalForce() *
		this->contactRadius_;
}

double BrakeCaliperDynamics::getFrictionCoefficient(void) const {
	return this->frictionCoefficient_;
}

double BrakeCaliperDynamics::getContactRadius(void) const {
	return this->contactRadius_;
}

double BrakeCaliperDynamics::calculateNormalForce(double pressure) const {
	return pressure * (std::acos(-1.0) *
		this->pistonDiameter_ * this->pistonDiameter_ / 4.0 *
		(static_cast<double>(this->pistonCount_) / 2.0));
}

double BrakeCaliperDynamics::getPistonDiameter(void) const {
	return this->pistonDiameter_;
}

unsigned int BrakeCaliperDynamics::getPistonCount(void) const {
	return this->pistonCount_;
}
