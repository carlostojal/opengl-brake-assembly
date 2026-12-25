///
/// BoltKinematics.cpp
/// Carlos Tojal (c) 2026
///

#include "BoltKinematics.hpp"

#include <algorithm>
#include <cmath>

using namespace brake_assembly::physics;

BoltKinematics::BoltKinematics(double threadPitch, double maximumTravel, double turnsPerSecond)
	: threadPitch_(threadPitch), maximumTravel_(maximumTravel), turnsPerSecond_(turnsPerSecond),
	  axialOffset_(0.0), targetOffset_(0.0) {
}

BoltKinematics::~BoltKinematics() = default;

void BoltKinematics::screwIn(void) {
	this->targetOffset_ = 0.0;
}

void BoltKinematics::screwOut(void) {
	this->targetOffset_ = this->maximumTravel_;
}

void BoltKinematics::toggle(void) {
	if(this->targetOffset_ == 0.0) {
		this->screwOut();
	} else {
		this->screwIn();
	}
}

void BoltKinematics::update(double elapsedSeconds) {
	if(!this->isMoving() || elapsedSeconds == 0.0) {
		return;
	}
	const double speed = this->threadPitch_ * this->turnsPerSecond_;
	const double remaining = std::abs(this->targetOffset_ - this->axialOffset_);
	// stop at the target, even if the frame step is larger than the remaining travel.
	if(elapsedSeconds >= remaining / speed) {
		this->axialOffset_ = this->targetOffset_;
		return;
	}
	const double direction = this->targetOffset_ > this->axialOffset_ ? 1.0 : -1.0;
	this->axialOffset_ = std::clamp(this->axialOffset_ + direction * speed * elapsedSeconds,
		0.0, this->maximumTravel_);
}

double BoltKinematics::getAxialOffset(void) const {
	return this->axialOffset_;
}

double BoltKinematics::getRotationRadians(void) const {
	return 2.0 * std::acos(-1.0) * (this->axialOffset_ / this->threadPitch_);
}

bool BoltKinematics::isMoving(void) const {
	return this->axialOffset_ != this->targetOffset_;
}

double BoltKinematics::getThreadPitch(void) const {
	return this->threadPitch_;
}

double BoltKinematics::getMaximumTravel(void) const {
	return this->maximumTravel_;
}

double BoltKinematics::getTurnsPerSecond(void) const {
	return this->turnsPerSecond_;
}
