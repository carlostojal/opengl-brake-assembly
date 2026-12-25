///
/// Camera.cpp
/// Carlos Tojal (c) 2026
///

#include "Camera.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>

using namespace brake_assembly::graphics;

Camera::Camera(GLuint binding)
	: ubo_(0), binding_(binding), position_(0.0f), orientation_(1.0f, 0.0f, 0.0f, 0.0f),
	  viewMatrix_(1.0f), projectionMatrix_(1.0f),
	  projectionType_(ProjectionType::Perspective), aspectRatio_(1.0f),
	  fovDegrees_(45.0f), perspectiveNear_(0.01f), perspectiveFar_(100.0f),
	  verticalSize_(1.0f), orthographicNear_(0.01f), orthographicFar_(100.0f) {
	this->updateProjection();
	const glm::mat4 matrices[] = {this->viewMatrix_, this->projectionMatrix_};
	glGenBuffers(1, &this->ubo_);
	glBindBuffer(GL_UNIFORM_BUFFER, this->ubo_);
	glBufferData(GL_UNIFORM_BUFFER, sizeof(matrices), matrices, GL_DYNAMIC_DRAW);
	const GLenum error = glGetError();
	glBindBuffer(GL_UNIFORM_BUFFER, 0);
	if(error != GL_NO_ERROR || !this->ubo_) {
		if(this->ubo_) {
			glDeleteBuffers(1, &this->ubo_);
		}
		throw std::runtime_error("Failed to create camera uniform buffer.");
	}
	this->bind();
}

Camera::~Camera() {
	if(this->ubo_) {
		glDeleteBuffers(1, &this->ubo_);
	}
}

const glm::vec3& Camera::getPosition(void) const {
	return this->position_;
}

void Camera::setPosition(const glm::vec3& position) {
	this->position_ = position;
	this->updateView();
}

const glm::quat& Camera::getOrientation(void) const {
	return this->orientation_;
}

void Camera::setOrientation(const glm::quat& orientation) {
	this->orientation_ = glm::normalize(orientation);
	this->updateView();
}

void Camera::lookAt(const glm::vec3& target, const glm::vec3& up) {
	this->setOrientation(glm::quatLookAtRH(glm::normalize(target - this->position_),
		glm::normalize(up)));
}

const glm::mat4& Camera::getViewMatrix(void) const {
	return this->viewMatrix_;
}

void Camera::setPerspective(float fovDegrees, float nearPlane, float farPlane) {
	this->fovDegrees_ = fovDegrees;
	this->perspectiveNear_ = nearPlane;
	this->perspectiveFar_ = farPlane;
	if(this->projectionType_ == ProjectionType::Perspective) {
		this->updateProjection();
	}
}

void Camera::setOrthographic(float verticalSize, float nearPlane, float farPlane) {
	this->verticalSize_ = verticalSize;
	this->orthographicNear_ = nearPlane;
	this->orthographicFar_ = farPlane;
	if(this->projectionType_ == ProjectionType::Orthographic) {
		this->updateProjection();
	}
}

float Camera::getOrthographicSize(void) const {
	return this->verticalSize_;
}

void Camera::setOrthographicSize(float verticalSize) {
	this->setOrthographic(verticalSize, this->orthographicNear_, this->orthographicFar_);
}

void Camera::setProjectionType(ProjectionType type) {
	this->projectionType_ = type;
	this->updateProjection();
}

ProjectionType Camera::getProjectionType(void) const {
	return this->projectionType_;
}

void Camera::setAspectRatio(float aspectRatio) {
	if(this->aspectRatio_ != aspectRatio) {
		this->aspectRatio_ = aspectRatio;
		this->updateProjection();
	}
}

void Camera::bind(void) const {
	glBindBufferBase(GL_UNIFORM_BUFFER, this->binding_, this->ubo_);
	glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

void Camera::updateView(void) {
	const glm::vec3 forward = this->orientation_ * glm::vec3(0.0f, 0.0f, -1.0f);
	const glm::vec3 up = this->orientation_ * glm::vec3(0.0f, 1.0f, 0.0f);
	this->viewMatrix_ = glm::lookAt(this->position_, this->position_ + forward, up);
	this->uploadMatrix(0, this->viewMatrix_);
}

void Camera::updateProjection(void) {
	if(this->projectionType_ == ProjectionType::Perspective) {
		this->projectionMatrix_ = glm::perspective(glm::radians(this->fovDegrees_),
			this->aspectRatio_, this->perspectiveNear_, this->perspectiveFar_);
	} else {
		const float halfHeight = this->verticalSize_ * 0.5f;
		const float halfWidth = halfHeight * this->aspectRatio_;
		this->projectionMatrix_ = glm::ortho(-halfWidth, halfWidth, -halfHeight, halfHeight,
			this->orthographicNear_, this->orthographicFar_);
	}
	if(this->ubo_) {
		this->uploadMatrix(sizeof(glm::mat4), this->projectionMatrix_);
	}
}

void Camera::uploadMatrix(GLintptr offset, const glm::mat4& matrix) const {
	glBindBuffer(GL_UNIFORM_BUFFER, this->ubo_);
	glBufferSubData(GL_UNIFORM_BUFFER, offset, sizeof(glm::mat4), glm::value_ptr(matrix));
	glBindBuffer(GL_UNIFORM_BUFFER, 0);
}
