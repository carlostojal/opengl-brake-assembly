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
	const auto boltMesh = meshLoader.load("assets/meshes/bolt.obj");
	this->createNode("Bolt_001", &boltGroup).setMesh(boltMesh);
	this->createNode("Bolt_002", &boltGroup).setMesh(boltMesh);
	this->createNode("Bolt_003", &boltGroup).setMesh(boltMesh);
	this->createNode("Bolt_004", &boltGroup).setMesh(boltMesh);
	this->createNode("Bolt_005", &boltGroup).setMesh(boltMesh);

	// create caliper
	this->createNode("Caliper").setMesh(meshLoader.load("assets/meshes/caliper.obj"));
}
