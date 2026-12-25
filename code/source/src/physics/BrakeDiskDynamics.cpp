///
/// BrakeDiskDynamics.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeDiskDynamics.hpp"

#include <cmath>

using namespace brake_assembly::physics;

BrakeDiskDynamics::BrakeDiskDynamics(double density, double outerRadius, double innerRadius, double thickness)
	: RigidRotorDynamics(BrakeDiskDynamics::calculateMomentOfInertia(density, outerRadius, innerRadius, thickness)),
	  density_(density), outerRadius_(outerRadius), innerRadius_(innerRadius), thickness_(thickness) {}

double BrakeDiskDynamics::calculateMass(double density, double outerRadius, double innerRadius, double thickness) {
	const double mass = density * std::acos(-1.0) * thickness *
		(outerRadius * outerRadius - innerRadius * innerRadius);
	return mass;
}

double BrakeDiskDynamics::calculateMomentOfInertia(double density, double outerRadius,
	double innerRadius, double thickness) {
	return 0.5 * BrakeDiskDynamics::calculateMass(density, outerRadius, innerRadius, thickness) *
		(outerRadius * outerRadius + innerRadius * innerRadius);
}

double BrakeDiskDynamics::getMass(void) const {
	return BrakeDiskDynamics::calculateMass(this->density_, this->outerRadius_, this->innerRadius_, this->thickness_);
}

double BrakeDiskDynamics::getDensity(void) const {
	return this->density_;
}

double BrakeDiskDynamics::getOuterRadius(void) const {
	return this->outerRadius_;
}

double BrakeDiskDynamics::getInnerRadius(void) const {
	return this->innerRadius_;
}

double BrakeDiskDynamics::getThickness(void) const {
	return this->thickness_;
}
