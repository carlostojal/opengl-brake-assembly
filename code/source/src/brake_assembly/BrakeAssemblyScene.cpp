///
/// BrakeAssemblyScene.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeAssemblyScene.hpp"
#include "graphics/AssimpMeshLoader.hpp"
#include "logging/Logger.hpp"

#include <cmath>
#include <stdexcept>

using namespace brake_assembly;

BrakeAssemblyScene::BrakeAssemblyScene(void)
	: renderMode_(RenderMode::Engineering), diskID_(0), caliperID_(0) {
	graphics::AssimpMeshLoader meshLoader;
	this->getRoot().setName("BrakeAssembly");

	// define the materials
	const std::shared_ptr<graphics::Material> darkSteel = std::make_shared<graphics::Material>(
		glm::vec3(0.055f, 0.070f, 0.085f), glm::vec3(0.45f), 24.0f, 0.12f);
	const std::shared_ptr<graphics::Material> brushedSteel = std::make_shared<graphics::Material>(
		glm::vec3(0.60f, 0.65f, 0.70f), glm::vec3(0.75f), 96.0f, 0.12f);
	const std::shared_ptr<graphics::Material> polishedSteel = std::make_shared<graphics::Material>(
		glm::vec3(0.72f, 0.77f, 0.82f), glm::vec3(0.95f), 128.0f, 0.10f);
	const std::shared_ptr<graphics::Material> redPaintedMetal = std::make_shared<graphics::Material>(
		glm::vec3(0.65f, 0.015f, 0.020f), glm::vec3(0.35f), 64.0f, 0.12f);

	// create hub
	graphics::SceneObject& hub = this->createNode("Hub");
	hub.setMesh(meshLoader.load("assets/meshes/hub.obj"));
	hub.setMaterial(darkSteel);

	// create disk
	// Hub spans Z [-0.010, 0.010]; disk half-thickness is 0.006.
	const float diskOffset = -0.016f;
	graphics::SceneObject& disk = this->createNode("Disk", &hub);
	disk.setMesh(meshLoader.load("assets/meshes/disk.obj"));
	disk.setMaterial(brushedSteel);
	disk.setPosition(glm::vec3(0.0f, 0.0f, diskOffset));
	this->diskID_ = disk.getID();
	this->diskAnimation_ = std::make_unique<BrakeDiskAnimation>(hub);

	// create bolts
	graphics::SceneObject& boltGroup = this->createNode("BoltGroup", &hub);
	// Bolt heads start at local Z -0.004 and shafts extend along -Z.
	boltGroup.setPosition(glm::vec3(0.0f, 0.0f, 0.014f));
	const std::shared_ptr<graphics::Mesh> boltMesh = meshLoader.load("assets/meshes/bolt.obj");
	// Hub holes lie on a radius of 0.052, starting at -Y and spaced by 72 degrees.
	const float boltCircleRadius = 0.052f;
	for(int i = 0; i < 5; ++i) {
		const float angle = glm::radians(-90.0f + 72.0f * static_cast<float>(i));
		graphics::SceneObject& bolt = this->createNode("Bolt_00" + std::to_string(i + 1), &boltGroup);
		bolt.setMesh(boltMesh);
		bolt.setMaterial(polishedSteel);
		bolt.setPosition(glm::vec3(boltCircleRadius * std::cos(angle),
			boltCircleRadius * std::sin(angle), 0.0f));
		this->boltAnimations_.try_emplace(bolt.getID(), bolt);
	}

	// create caliper
	// The mesh opens towards local +X; turn it inwards at the disk's right rim.
	graphics::SceneObject& caliper = this->createNode("Caliper");
	caliper.setMesh(meshLoader.load("assets/meshes/caliper.obj"));
	caliper.setMaterial(redPaintedMetal);
	caliper.setPosition(glm::vec3(0.145f, 0.0f, diskOffset));
	caliper.setRotationEuler(glm::vec3(0.0f, 0.0f, 180.0f));
	this->caliperID_ = caliper.getID();

	// Compile programs once so mode changes only select existing resources.
	this->baseShader_ = std::make_shared<graphics::Shader>(
		"assets/shaders/base-vs.glsl", "assets/shaders/base-fs.glsl");
	this->baseShader_->bindUniformBlock("Camera", 0);
	this->goochShader_ = std::make_shared<graphics::Shader>(
		"assets/shaders/gooch-vs.glsl", "assets/shaders/gooch-fs.glsl");
	this->goochShader_->bindUniformBlock("Camera", 0);
	this->goochShader_->bind();
	this->goochShader_->setFloat("SilhouetteThreshold", 0.35f);
	graphics::Shader::unbind();
	this->blinnPhongShader_ = std::make_shared<graphics::Shader>(
		"assets/shaders/blinn-phong-vs.glsl", "assets/shaders/blinn-phong-fs.glsl");
	this->blinnPhongShader_->bindUniformBlock("Camera", 0);
	this->diskShader_ = std::make_shared<graphics::Shader>(
		"assets/shaders/blinn-phong-vs.glsl", "assets/shaders/disk-fs.glsl");
	this->diskShader_->bindUniformBlock("Camera", 0);

	// White directional light shining from above and in front of the assembly.
	const std::shared_ptr<graphics::Light> light = std::make_shared<graphics::Light>(
		defaultLightDirection_, glm::vec3(1.0f), 0.9f);
	this->setLight(light);
	this->setAmbientLightColor(glm::vec3(1.0f));

	// Frame the assembly and configure the parameters retained by both projection modes.
	const std::shared_ptr<graphics::Camera> camera = std::make_shared<graphics::Camera>(0);
	camera->setPosition(glm::vec3(0.28f, 0.18f, 0.55f));
	camera->lookAt(glm::vec3(0.0f));
	camera->setPerspective(45.0f, 0.01f, 10.0f);
	camera->setOrthographic(0.45f, 0.01f, 10.0f);
	camera->setProjectionType(graphics::ProjectionType::Orthographic);
	this->setCamera(camera);
	this->cameraController_ = std::make_shared<graphics::OrbitCameraController>(camera,
		glm::vec3(0.0f), 0.25f, 3.0f);
	this->setRenderMode(RenderMode::Engineering);
}

void BrakeAssemblyScene::setRenderMode(RenderMode mode) {
	if(mode != RenderMode::Engineering && mode != RenderMode::Realistic) {
		throw std::invalid_argument("Invalid brake assembly rendering mode.");
	}
	if(!this->getCamera() || !this->cameraController_ ||
		this->cameraController_->getCamera() != this->getCamera()) {
		throw std::logic_error("The scene camera must match its orbital controller.");
	}
	this->cameraController_->setProjectionType(mode == RenderMode::Engineering ?
		graphics::ProjectionType::Orthographic : graphics::ProjectionType::Perspective);
	this->renderMode_ = mode;
	this->applySurfaceShaders();
	logging::Logger::info(mode == RenderMode::Engineering ?
		"Engineering mode: orthographic projection." :
		"Realistic mode: perspective projection.");
}

void BrakeAssemblyScene::toggleLighting(void) {
	this->lightingEnabled_ = !this->lightingEnabled_;
	this->applySurfaceShaders();
	logging::Logger::info(this->lightingEnabled_ ? "Lighting enabled." : "Lighting disabled.");
}

void BrakeAssemblyScene::toggleLightDirection(void) {
	const std::shared_ptr<graphics::Light>& light = this->getLight();
	if(!light) {
		return;
	}
	this->grazingLight_ = !this->grazingLight_;
	light->setDirection(this->grazingLight_ ? grazingLightDirection_ : defaultLightDirection_);
	logging::Logger::info(this->grazingLight_ ? "Grazing light direction." : "Default light direction.");
}

void BrakeAssemblyScene::applySurfaceShaders(void) {
	if(!this->lightingEnabled_) {
		this->setShaderForAll(this->baseShader_);
		return;
	}
	if(this->renderMode_ == RenderMode::Engineering) {
		this->setShaderForAll(this->goochShader_);
		return;
	}
	this->setShaderForAll(this->blinnPhongShader_);
	this->findNodeByID(this->diskID_)->setShader(this->diskShader_);
}

RenderMode BrakeAssemblyScene::getRenderMode(void) const {
	return this->renderMode_;
}

const std::shared_ptr<graphics::OrbitCameraController>& BrakeAssemblyScene::getCameraController(void) const {
	return this->cameraController_;
}

void BrakeAssemblyScene::update(double elapsedSeconds) {
	this->diskAnimation_->update(elapsedSeconds, 0.0, this->caliperDynamics_.getBrakingTorque());
	for(std::pair<const std::uint32_t, BoltAnimation>& animation : this->boltAnimations_) {
		animation.second.update(elapsedSeconds);
	}
}

void BrakeAssemblyScene::handleObjectClick(std::uint32_t id) {
	if(id == this->caliperID_) {
		const double brakePressure = 3000.0; // Pa, reduced for testing the disk alone.
		this->caliperDynamics_.engage(brakePressure);
		return;
	}
	const std::unordered_map<std::uint32_t, BoltAnimation>::iterator animation = this->boltAnimations_.find(id);
	if(animation != this->boltAnimations_.end()) {
		animation->second.toggle();
	}
}

bool BrakeAssemblyScene::handleObjectScroll(std::uint32_t id, double scrollOffset) {
	if(id != this->diskID_) {
		return false;
	}
	// N m s per scroll unit: larger offsets deliver proportionally larger angular impulses.
	const double impulsePerScrollUnit = 0.05;
	this->diskAnimation_->applyAngularImpulse(scrollOffset * impulsePerScrollUnit);
	return true;
}

const physics::BrakeDiskDynamics& BrakeAssemblyScene::getDiskDynamics(void) const {
	return this->diskAnimation_->getDynamics();
}

void BrakeAssemblyScene::releaseBrake(void) {
	this->caliperDynamics_.release();
}

const physics::BrakeCaliperDynamics& BrakeAssemblyScene::getCaliperDynamics(void) const {
	return this->caliperDynamics_;
}
