///
/// Scene.cpp
/// Carlos Tojal (c) 2026
///

#include "Scene.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <cmath>

using namespace brake_assembly::graphics;

Scene::Scene(void) : last_node_id_(0), root_(0), ambientLightColor_(1.0f) {
	this->root_.setName("Root");
}

SceneObject& Scene::getRoot(void) {
	return this->root_;
}

SceneObject& Scene::createNode(const std::string& name, SceneObject* parent) {
	if(this->last_node_id_ == std::numeric_limits<std::uint32_t>::max()) {
		throw std::overflow_error("No more scene node identifiers are available.");
	}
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

SceneObject* Scene::findNodeByID(std::uint32_t id) {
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

void Scene::setLight(const std::shared_ptr<Light>& light) {
	this->light_ = light;
}

const std::shared_ptr<Light>& Scene::getLight(void) const {
	return this->light_;
}

void Scene::setAmbientLightColor(const glm::vec3& color) {
	for(int i = 0; i < 3; ++i) {
		if(!std::isfinite(color[i]) || color[i] < 0.0f) {
			throw std::invalid_argument("Ambient light color must contain finite, nonnegative values.");
		}
	}
	this->ambientLightColor_ = color;
}

const glm::vec3& Scene::getAmbientLightColor(void) const {
	return this->ambientLightColor_;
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
	glEnable(GL_STENCIL_TEST);
	glStencilMask(0xFF);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	try {
		this->renderNode(this->root_);
	} catch(...) {
		glDisable(GL_STENCIL_TEST);
		throw;
	}
	glDisable(GL_STENCIL_TEST);
	Shader::unbind();
}

void Scene::renderNode(const SceneObject& node) const {
	if(node.getMesh() && node.getShader()) {
		if(node.getID() > 255) {
			throw std::overflow_error("Stencil picking supports drawable node IDs up to 255.");
		}
		glStencilFunc(GL_ALWAYS, static_cast<GLint>(node.getID()), 0xFF);
		static const Light disabledLight(glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(1.0f), 0.0f);
		node.getShader()->bind();
		node.getShader()->setLight(this->light_ ? *this->light_ : disabledLight);
		node.getShader()->setAmbientLightColor(this->ambientLightColor_);
	}
	node.render(this->camera_ ? this->camera_->getViewMatrix() : glm::mat4(1.0f));
	for(const SceneObject* child : node.getConstChildren()) {
		if(child) {
			this->renderNode(*child);
		}
	}
}

void Scene::update(double elapsedSeconds) {
	if(!std::isfinite(elapsedSeconds) || elapsedSeconds < 0.0) {
		throw std::invalid_argument("Frame time must be finite and nonnegative.");
	}
	this->updateNode(this->root_, elapsedSeconds);
}

void Scene::updateNode(SceneObject& node, double elapsedSeconds) {
	if(node.onUpdate) {
		node.onUpdate(elapsedSeconds);
	}
	for(SceneObject* child : node.getChildren()) {
		if(child) {
			this->updateNode(*child, elapsedSeconds);
		}
	}
}
