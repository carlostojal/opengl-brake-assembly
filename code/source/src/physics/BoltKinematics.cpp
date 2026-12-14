///
/// BoltKinematics.cpp
/// Carlos Tojal (c) 2026
///

#include "BoltKinematics.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace brake_assembly::physics;

BoltKinematics::BoltKinematics(double threadPitch, double maximumTravel, double turnsPerSecond)
	: threadPitch_(threadPitch), maximumTravel_(maximumTravel), turnsPerSecond_(turnsPerSecond),
	  axialOffset_(0.0), targetOffset_(0.0) {
	if(!std::isfinite(threadPitch) || !std::isfinite(maximumTravel) || !std::isfinite(turnsPerSecond) ||
		threadPitch <= 0.0 || maximumTravel <= 0.0 || turnsPerSecond <= 0.0 ||
		!std::isfinite(threadPitch * turnsPerSecond) || threadPitch * turnsPerSecond <= 0.0 ||
		!std::isfinite(2.0 * std::acos(-1.0) * (maximumTravel / threadPitch))) {
		throw std::invalid_argument("Screw pitch, travel and speed must define finite, positive motion.");
	}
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
	if(!std::isfinite(elapsedSeconds) || elapsedSeconds < 0.0) {
		throw std::invalid_argument("Elapsed time must be finite and nonnegative.");
	}
	if(!this->isMoving() || elapsedSeconds == 0.0) {
		return;
	}
	const double speed = this->threadPitch_ * this->turnsPerSecond_;
	const double remaining = std::abs(this->targetOffset_ - this->axialOffset_);
	// Compare time before multiplying so very large frame intervals cannot overflow the step.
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
