///
/// BrakeDiskDynamics.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeDiskDynamics.hpp"

#include <cmath>

using namespace brake_assembly::physics;

BrakeDiskDynamics::BrakeDiskDynamics(void)
	: RigidRotorDynamics(BrakeDiskDynamics::calculateMomentOfInertia()) {}

double BrakeDiskDynamics::calculateMass(void) {
	return BrakeDiskDynamics::density_ * std::acos(-1.0) * BrakeDiskDynamics::thickness_ *
		(BrakeDiskDynamics::outerRadius_ * BrakeDiskDynamics::outerRadius_ -
		BrakeDiskDynamics::innerRadius_ * BrakeDiskDynamics::innerRadius_);
}

double BrakeDiskDynamics::calculateMomentOfInertia(void) {
	return 0.5 * BrakeDiskDynamics::calculateMass() *
		(BrakeDiskDynamics::outerRadius_ * BrakeDiskDynamics::outerRadius_ +
		BrakeDiskDynamics::innerRadius_ * BrakeDiskDynamics::innerRadius_);
}

double BrakeDiskDynamics::getMass(void) const {
	return BrakeDiskDynamics::calculateMass();
}

double BrakeDiskDynamics::getDensity(void) const {
	return BrakeDiskDynamics::density_;
}

double BrakeDiskDynamics::getOuterRadius(void) const {
	return BrakeDiskDynamics::outerRadius_;
}

double BrakeDiskDynamics::getInnerRadius(void) const {
	return BrakeDiskDynamics::innerRadius_;
}

double BrakeDiskDynamics::getThickness(void) const {
	return BrakeDiskDynamics::thickness_;
}
