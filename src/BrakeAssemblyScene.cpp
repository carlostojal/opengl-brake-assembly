///
/// BrakeAssemblyScene.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeAssemblyScene.hpp"
#include "graphics/AssimpMeshLoader.hpp"

using namespace brake_assembly;

BrakeAssemblyScene::BrakeAssemblyScene(void) {
	graphics::AssimpMeshLoader meshLoader;
	this->getRoot().setName("BrakeAssembly");

	// create hub
	graphics::SceneObject& hub = this->createNode("Hub");
	hub.setMesh(meshLoader.load("assets/meshes/hub.obj"));

	// create disk
	this->createNode("Disk", &hub).setMesh(meshLoader.load("assets/meshes/disk.obj"));

	// create bolts
	graphics::SceneObject& boltGroup = this->createNode("BoltGroup", &hub);
	const std::shared_ptr<graphics::Mesh> boltMesh = meshLoader.load("assets/meshes/bolt.obj");
	this->createNode("Bolt_001", &boltGroup).setMesh(boltMesh);
	this->createNode("Bolt_002", &boltGroup).setMesh(boltMesh);
	this->createNode("Bolt_003", &boltGroup).setMesh(boltMesh);
	this->createNode("Bolt_004", &boltGroup).setMesh(boltMesh);
	this->createNode("Bolt_005", &boltGroup).setMesh(boltMesh);

	// create caliper
	this->createNode("Caliper").setMesh(meshLoader.load("assets/meshes/caliper.obj"));

	// share the blue shader across all existing scene objects
	const std::shared_ptr<graphics::Shader> shader = std::make_shared<graphics::Shader>(
		"assets/shaders/mesh-vs.glsl", "assets/shaders/mesh-fs.glsl");
	shader->bindUniformBlock("Camera", 0);
	this->setShaderForAll(shader);

	// frame the assembly with a perspective camera
	const std::shared_ptr<graphics::Camera> camera = std::make_shared<graphics::Camera>(0);
	camera->setPosition(glm::vec3(0.28f, 0.18f, 0.55f));
	camera->lookAt(glm::vec3(0.0f));
	camera->setPerspective(45.0f, 0.01f, 10.0f);
	camera->setOrthographic(0.45f, 0.01f, 10.0f);
	this->setCamera(camera);
}
