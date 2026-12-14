///
/// BrakeDiskDynamics.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeDiskDynamics.hpp"

#include <cmath>
#include <stdexcept>

using namespace brake_assembly::physics;

BrakeDiskDynamics::BrakeDiskDynamics(double density, double outerRadius, double innerRadius, double thickness)
	: RigidRotorDynamics(BrakeDiskDynamics::calculateMomentOfInertia(density, outerRadius, innerRadius, thickness)),
	  density_(density), outerRadius_(outerRadius), innerRadius_(innerRadius), thickness_(thickness) {}

double BrakeDiskDynamics::calculateMass(double density, double outerRadius, double innerRadius, double thickness) {
	if(!std::isfinite(density) || density <= 0.0 || !std::isfinite(outerRadius) ||
		!std::isfinite(innerRadius) || innerRadius < 0.0 || outerRadius <= innerRadius ||
		!std::isfinite(thickness) || thickness <= 0.0) {
		throw std::invalid_argument("Invalid disk density or dimensions.");
	}
	const double mass = density * std::acos(-1.0) * thickness *
		(outerRadius * outerRadius - innerRadius * innerRadius);
	if(!std::isfinite(mass) || mass <= 0.0) {
		throw std::invalid_argument("Disk dimensions and density must produce a finite, positive mass.");
	}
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
