///
/// BrakeAssemblyScene.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeAssemblyScene.hpp"
#include "graphics/AssimpMeshLoader.hpp"

#include <cmath>

using namespace brake_assembly;

BrakeAssemblyScene::BrakeAssemblyScene(void) {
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
	}

	// create caliper
	// The caliper opens towards -X; center its slot on the disk plane at the right rim.
	graphics::SceneObject& caliper = this->createNode("Caliper");
	caliper.setMesh(meshLoader.load("assets/meshes/caliper.obj"));
	caliper.setMaterial(redPaintedMetal);
	caliper.setPosition(glm::vec3(0.145f, 0.0f, diskOffset));

	// share the Blinn-Phong shader across all existing scene objects
	const std::shared_ptr<graphics::Shader> shader = std::make_shared<graphics::Shader>(
		"assets/shaders/blinn-phong-vs.glsl", "assets/shaders/blinn-phong-fs.glsl");
	shader->bindUniformBlock("Camera", 0);
	this->setShaderForAll(shader);

	// White directional light shining from above and in front of the assembly.
	const std::shared_ptr<graphics::Light> light = std::make_shared<graphics::Light>(
		glm::vec3(-0.3f, -0.6f, -1.0f), glm::vec3(1.0f), 0.9f);
	this->setLight(light);
	this->setAmbientLightColor(glm::vec3(1.0f));

	// frame the assembly with a perspective camera
	const std::shared_ptr<graphics::Camera> camera = std::make_shared<graphics::Camera>(0);
	camera->setPosition(glm::vec3(0.28f, 0.18f, 0.55f));
	camera->lookAt(glm::vec3(0.0f));
	camera->setPerspective(45.0f, 0.01f, 10.0f);
	camera->setOrthographic(0.45f, 0.01f, 10.0f);
	this->setCamera(camera);
}
