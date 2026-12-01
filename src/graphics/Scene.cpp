///
/// Scene.cpp
/// Carlos Tojal (c) 2026
///

#include "Scene.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

using namespace brake_assembly::graphics;

Scene::Scene(void) : last_node_id_(0), root_(0) {
	this->root_.setName("Root");
}

SceneObject& Scene::getRoot(void) {
	return this->root_;
}

SceneObject& Scene::createNode(const std::string& name, SceneObject* parent) {
	if(!parent) {
		parent = &this->root_;
	}

	std::unique_ptr<SceneObject> node = std::make_unique<SceneObject>(this->last_node_id_ + 1);
	node->setName(name);
	this->nodes_.push_back(std::move(node));
	try {
		this->nodes_.back()->setParent(parent);
	} catch(...) {
		this->nodes_.pop_back();
		throw;
	}
	++this->last_node_id_;
	return *this->nodes_.back();
}

SceneObject* Scene::findNodeByID(std::uint64_t id) {
	if(this->root_.getID() == id) {
		return &this->root_;
	}
	for(const std::unique_ptr<SceneObject>& node : this->nodes_) {
		if(node->getID() == id) {
			return node.get();
		}
	}
	return nullptr;
}

SceneObject* Scene::findNodeByName(const std::string& name) {
	if(this->root_.getName() == name) {
		return &this->root_;
	}
	for(const std::unique_ptr<SceneObject>& node : this->nodes_) {
		if(node->getName() == name) {
			return node.get();
		}
	}
	return nullptr;
}

void Scene::setShaderForAll(const std::shared_ptr<Shader>& shader) {
	this->root_.setShader(shader);
	for(const std::unique_ptr<SceneObject>& node : this->nodes_) {
		node->setShader(shader);
	}
}

void Scene::setCamera(const std::shared_ptr<Camera>& camera) {
	this->camera_ = camera;
}

const std::shared_ptr<Camera>& Scene::getCamera(void) const {
	return this->camera_;
}

void Scene::render(void) const {
	if(this->camera_) {
		GLint viewport[4];
		glGetIntegerv(GL_VIEWPORT, viewport);
		if(viewport[2] <= 0 || viewport[3] <= 0) {
			return;
		}
		this->camera_->setAspectRatio(static_cast<float>(viewport[2]) / viewport[3]);
		this->camera_->bind();
	}
	this->renderNode(this->root_);
	Shader::unbind();
}

void Scene::renderNode(const SceneObject& node) const {
	node.render();
	for(const SceneObject* child : node.getConstChildren()) {
		if(child) {
			this->renderNode(*child);
		}
	}
}
