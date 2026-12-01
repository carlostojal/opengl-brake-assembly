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

	auto node = std::make_unique<SceneObject>(this->last_node_id_ + 1);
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
	for(const auto& node : this->nodes_) {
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
	for(const auto& node : this->nodes_) {
		if(node->getName() == name) {
			return node.get();
		}
	}
	return nullptr;
}

void Scene::render(void) const {
	this->renderNode(this->root_);
}

void Scene::renderNode(const SceneObject& node) const {
	node.render();
	for(const SceneObject* child : node.getConstChildren()) {
		if(child) {
			this->renderNode(*child);
		}
	}
}
