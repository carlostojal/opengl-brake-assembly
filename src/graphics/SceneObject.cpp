///
/// SceneObject.cpp
/// Carlos Tojal (c) 2026
///

#include "SceneObject.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "logging/Logger.hpp"

using namespace brake_assembly::graphics;

SceneObject::SceneObject(std::uint64_t id)
	: id_(id),
	  name_("SceneObject_" + std::to_string(this->id_)), parent_(nullptr),
	  rotation_(1.0f, 0.0f, 0.0f, 0.0f), position_(0.0f) {}

SceneObject::~SceneObject() {
	this->setParent(nullptr);
	for(SceneObject* child : this->children_) {
		if(child && child->parent_ == this) {
			child->parent_ = nullptr;
		}
	}
}

std::uint64_t SceneObject::getID(void) const {
	return this->id_;
}

const std::string& SceneObject::getName(void) const {
	return this->name_;
}

void SceneObject::setName(const std::string& name) {
	this->name_ = name;
}

SceneObject* SceneObject::getParent(void) {
	return this->parent_;
}

const SceneObject* SceneObject::getConstParent(void) const {
	return this->parent_;
}

std::vector<SceneObject*>& SceneObject::getChildren(void) {
	return this->children_;
}

const std::vector<SceneObject*>& SceneObject::getConstChildren(void) const {
	return this->children_;
}

void SceneObject::setParent(SceneObject* parent) {
	if(parent == this->parent_) {
		return;
	}
	for(const SceneObject* ancestor = parent; ancestor; ancestor = ancestor->parent_) {
		if(ancestor == this) {
			throw std::invalid_argument("A scene object cannot be its own ancestor.");
		}
	}
	if(parent) {
		auto& siblings = parent->children_;
		// not yet registered as a child of the parent
		if(std::find(siblings.begin(), siblings.end(), this) == siblings.end()) {
			siblings.push_back(this);
		}
	}
	// detach the old parent
	if(this->parent_) {
		auto& siblings = this->parent_->children_;
		siblings.erase(std::remove(siblings.begin(), siblings.end(), this), siblings.end());
	}
	this->parent_ = parent;
}

void SceneObject::addChild(SceneObject* child) {
	if(!child) {
		throw std::invalid_argument("A scene object child cannot be null.");
	}
	child->setParent(this);
}

void SceneObject::removeChild(SceneObject* child) {
	if(child && child->parent_ == this) {
		child->setParent(nullptr);
	}
}

const glm::quat& SceneObject::getRotation(void) const {
	return this->rotation_;
}

void SceneObject::setRotationQuat(const glm::quat& rotation) {
	const float length = glm::length(rotation);
	if(!std::isfinite(length) || length <= 0.0f) {
		throw std::invalid_argument("Rotation must be a finite, nonzero quaternion.");
	}
	this->rotation_ = glm::normalize(rotation);
}

void SceneObject::setRotationEuler(const glm::vec3& rotationDegrees) {
	if(!std::isfinite(rotationDegrees.x) || !std::isfinite(rotationDegrees.y) ||
		!std::isfinite(rotationDegrees.z)) {
		throw std::invalid_argument("Euler rotation angles must be finite.");
	}
	this->setRotationQuat(glm::quat(glm::radians(rotationDegrees)));
}

const glm::vec3& SceneObject::getPosition(void) const {
	return this->position_;
}

void SceneObject::setPosition(const glm::vec3& position) {
	this->position_ = position;
}

glm::mat4 SceneObject::getLocalTransform(void) const {
	return glm::translate(glm::mat4(1.0f), this->position_) * glm::mat4_cast(this->rotation_);
}

glm::mat4 SceneObject::getWorldTransform(void) const {
	if(this->parent_) {
		return this->parent_->getWorldTransform() * this->getLocalTransform();
	}
	return this->getLocalTransform();
}

void SceneObject::render(void) const {
	// brake_assembly::logging::Logger::info("Rendering object " + this->name_);
	if(!this->mesh_) {
		return;
	}
	GLint program = 0;
	glGetIntegerv(GL_CURRENT_PROGRAM, &program);
	if(program == 0) {
		return;
	}
	const GLint modelMatrixLocation = glGetUniformLocation(program, "ModelMatrix");
	if(modelMatrixLocation >= 0) {
		const glm::mat4 modelMatrix = this->getWorldTransform();
		glUniformMatrix4fv(modelMatrixLocation, 1, GL_FALSE, glm::value_ptr(modelMatrix));
	}
	this->mesh_->draw();
}

void SceneObject::setMesh(const std::shared_ptr<Mesh>& mesh) {
	this->mesh_ = mesh;
}

const std::shared_ptr<Mesh>& SceneObject::getMesh(void) const {
	return this->mesh_;
}
