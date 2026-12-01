///
/// BrakeCaliperDynamics.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeCaliperDynamics.hpp"

#include <cmath>
#include <stdexcept>

using namespace brake_assembly::physics;

BrakeCaliperDynamics::BrakeCaliperDynamics(double frictionCoefficient, double contactRadius,
	double maximumPressure, double pistonDiameter, unsigned int pistonCount)
	: frictionCoefficient_(frictionCoefficient), contactRadius_(contactRadius),
	  maximumPressure_(maximumPressure), pistonDiameter_(pistonDiameter), pistonCount_(pistonCount),
	  engaged_(false) {
	if(!std::isfinite(frictionCoefficient) || frictionCoefficient < 0.0 ||
		!std::isfinite(contactRadius) || contactRadius <= 0.0 ||
		!std::isfinite(maximumPressure) || maximumPressure < 0.0 ||
		!std::isfinite(pistonDiameter) || pistonDiameter <= 0.0 ||
		pistonCount == 0 || pistonCount % 2 != 0 || !std::isfinite(this->getMaximumNormalForce()) ||
		!std::isfinite(2.0 * frictionCoefficient * this->getMaximumNormalForce() * contactRadius)) {
		throw std::invalid_argument("Invalid caliper friction, geometry or hydraulic parameters.");
	}
}

BrakeCaliperDynamics::~BrakeCaliperDynamics() = default;

void BrakeCaliperDynamics::setEngaged(bool engaged) {
	this->engaged_ = engaged;
}

bool BrakeCaliperDynamics::isEngaged(void) const {
	return this->engaged_;
}

double BrakeCaliperDynamics::getNormalForce(void) const {
	return this->engaged_ ? this->getMaximumNormalForce() : 0.0;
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

double BrakeCaliperDynamics::getMaximumNormalForce(void) const {
	return this->maximumPressure_ * std::acos(-1.0) *
		this->pistonDiameter_ * this->pistonDiameter_ / 4.0 *
		(static_cast<double>(this->pistonCount_) / 2.0);
}

double BrakeCaliperDynamics::getMaximumPressure(void) const {
	return this->maximumPressure_;
}

double BrakeCaliperDynamics::getPistonDiameter(void) const {
	return this->pistonDiameter_;
}

unsigned int BrakeCaliperDynamics::getPistonCount(void) const {
	return this->pistonCount_;
}
