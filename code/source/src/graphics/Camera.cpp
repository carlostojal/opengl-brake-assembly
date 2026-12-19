///
/// Camera.cpp
/// Carlos Tojal (c) 2026
///

#include "Camera.hpp"

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <stdexcept>

using namespace brake_assembly::graphics;

Camera::Camera(GLuint binding)
	: ubo_(0), binding_(binding), position_(0.0f), orientation_(1.0f, 0.0f, 0.0f, 0.0f),
	  viewMatrix_(1.0f), projectionMatrix_(1.0f),
	  projectionType_(ProjectionType::Perspective), aspectRatio_(1.0f),
	  fovDegrees_(45.0f), perspectiveNear_(0.01f), perspectiveFar_(100.0f),
	  verticalSize_(1.0f), orthographicNear_(0.01f), orthographicFar_(100.0f) {
	if(!glfwGetCurrentContext() || !glGenBuffers) {
		throw std::logic_error("Camera creation requires a current OpenGL context and initialized GLEW.");
	}
	GLint maxBindings = 0;
	glGetIntegerv(GL_MAX_UNIFORM_BUFFER_BINDINGS, &maxBindings);
	if(this->binding_ >= static_cast<GLuint>(maxBindings)) {
		throw std::invalid_argument("Camera buffer binding point is outside the supported range.");
	}
	this->updateProjection();
	const glm::mat4 matrices[] = {this->viewMatrix_, this->projectionMatrix_};
	GLint previousBuffer = 0;
	glGetIntegerv(GL_UNIFORM_BUFFER_BINDING, &previousBuffer);
	glGenBuffers(1, &this->ubo_);
	glBindBuffer(GL_UNIFORM_BUFFER, this->ubo_);
	glBufferData(GL_UNIFORM_BUFFER, sizeof(matrices), matrices, GL_DYNAMIC_DRAW);
	const GLenum error = glGetError();
	glBindBuffer(GL_UNIFORM_BUFFER, previousBuffer);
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
	if(!std::isfinite(position.x) || !std::isfinite(position.y) || !std::isfinite(position.z)) {
		throw std::invalid_argument("Camera position must contain finite values.");
	}
	this->position_ = position;
	this->updateView();
}

const glm::quat& Camera::getOrientation(void) const {
	return this->orientation_;
}

void Camera::setOrientation(const glm::quat& orientation) {
	const float length = glm::length(orientation);
	if(!std::isfinite(length) || length <= 0.0f) {
		throw std::invalid_argument("Camera orientation must be a finite, nonzero quaternion.");
	}
	this->orientation_ = glm::normalize(orientation);
	this->updateView();
}

void Camera::lookAt(const glm::vec3& target, const glm::vec3& up) {
	if(!std::isfinite(target.x) || !std::isfinite(target.y) || !std::isfinite(target.z) ||
		!std::isfinite(up.x) || !std::isfinite(up.y) || !std::isfinite(up.z)) {
		throw std::invalid_argument("Camera target and up vector must contain finite values.");
	}
	const glm::vec3 direction = target - this->position_;
	const float distance = glm::length(direction);
	const float upLength = glm::length(up);
	if(!std::isfinite(distance) || distance <= 0.0f || !std::isfinite(upLength) || upLength <= 0.0f) {
		throw std::invalid_argument("Camera target must differ from its position and up must be nonzero.");
	}
	const glm::vec3 forward = direction / distance;
	const glm::vec3 normalizedUp = up / upLength;
	if(glm::length(glm::cross(forward, normalizedUp)) <= 1e-6f) {
		throw std::invalid_argument("Camera up vector must not be parallel to its viewing direction.");
	}
	this->setOrientation(glm::quatLookAtRH(forward, normalizedUp));
}

const glm::mat4& Camera::getViewMatrix(void) const {
	return this->viewMatrix_;
}

const glm::mat4& Camera::getProjectionMatrix(void) const {
	return this->projectionMatrix_;
}

void Camera::setPerspective(float fovDegrees, float nearPlane, float farPlane) {
	if(!std::isfinite(fovDegrees) || !std::isfinite(nearPlane) || !std::isfinite(farPlane) ||
		fovDegrees <= 0.0f || fovDegrees >= 180.0f || nearPlane <= 0.0f || farPlane <= nearPlane) {
		throw std::invalid_argument("Invalid perspective projection parameters.");
	}
	this->fovDegrees_ = fovDegrees;
	this->perspectiveNear_ = nearPlane;
	this->perspectiveFar_ = farPlane;
	if(this->projectionType_ == ProjectionType::Perspective) {
		this->updateProjection();
	}
}

void Camera::setOrthographic(float verticalSize, float nearPlane, float farPlane) {
	if(!std::isfinite(verticalSize) || !std::isfinite(nearPlane) || !std::isfinite(farPlane) ||
		verticalSize <= 0.0f || farPlane <= nearPlane) {
		throw std::invalid_argument("Invalid orthographic projection parameters.");
	}
	this->verticalSize_ = verticalSize;
	this->orthographicNear_ = nearPlane;
	this->orthographicFar_ = farPlane;
	if(this->projectionType_ == ProjectionType::Orthographic) {
		this->updateProjection();
	}
}

float Camera::getPerspectiveFovDegrees(void) const {
	return this->fovDegrees_;
}

float Camera::getOrthographicSize(void) const {
	return this->verticalSize_;
}

void Camera::setOrthographicSize(float verticalSize) {
	this->setOrthographic(verticalSize, this->orthographicNear_, this->orthographicFar_);
}

void Camera::switchProjection(ProjectionType type, const glm::vec3& focusPoint) {
	if(type != ProjectionType::Perspective && type != ProjectionType::Orthographic) {
		throw std::invalid_argument("Invalid camera projection type.");
	}
	if(type == this->projectionType_) {
		return;
	}
	if(!std::isfinite(focusPoint.x) || !std::isfinite(focusPoint.y) || !std::isfinite(focusPoint.z)) {
		throw std::invalid_argument("Camera focus point must contain finite values.");
	}
	const glm::vec3 forward = this->orientation_ * glm::vec3(0.0f, 0.0f, -1.0f);
	const float focusDistance = glm::dot(focusPoint - this->position_, forward);
	if(!std::isfinite(focusDistance) || focusDistance <= 0.0f) {
		throw std::invalid_argument("Camera focus point must be in front of the camera.");
	}
	const float fieldHeightFactor = 2.0f * std::tan(glm::radians(this->fovDegrees_) * 0.5f);
	if(type == ProjectionType::Orthographic) {
		this->setOrthographicSize(focusDistance * fieldHeightFactor);
	} else {
		const float distance = this->verticalSize_ / fieldHeightFactor;
		if(!std::isfinite(distance) || distance <= 0.0f) {
			throw std::invalid_argument("Matching perspective distance must be finite and positive.");
		}
		this->setPosition(this->position_ + forward * (focusDistance - distance));
	}
	this->setProjectionType(type);
}

void Camera::setProjectionType(ProjectionType type) {
	if(type != ProjectionType::Perspective && type != ProjectionType::Orthographic) {
		throw std::invalid_argument("Invalid camera projection type.");
	}
	this->projectionType_ = type;
	this->updateProjection();
}

ProjectionType Camera::getProjectionType(void) const {
	return this->projectionType_;
}

void Camera::setAspectRatio(float aspectRatio) {
	if(!std::isfinite(aspectRatio) || aspectRatio <= 0.0f) {
		throw std::invalid_argument("Camera aspect ratio must be finite and positive.");
	}
	if(this->aspectRatio_ != aspectRatio) {
		this->aspectRatio_ = aspectRatio;
		this->updateProjection();
	}
}

void Camera::bind(void) const {
	GLint previousBuffer = 0;
	glGetIntegerv(GL_UNIFORM_BUFFER_BINDING, &previousBuffer);
	glBindBufferBase(GL_UNIFORM_BUFFER, this->binding_, this->ubo_);
	glBindBuffer(GL_UNIFORM_BUFFER, previousBuffer);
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
	GLint previousBuffer = 0;
	glGetIntegerv(GL_UNIFORM_BUFFER_BINDING, &previousBuffer);
	glBindBuffer(GL_UNIFORM_BUFFER, this->ubo_);
	glBufferSubData(GL_UNIFORM_BUFFER, offset, sizeof(glm::mat4), glm::value_ptr(matrix));
	glBindBuffer(GL_UNIFORM_BUFFER, previousBuffer);
}
