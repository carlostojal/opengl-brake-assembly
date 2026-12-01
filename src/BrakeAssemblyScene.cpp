///
/// BrakeAssemblyScene.cpp
/// Carlos Tojal (c) 2026
///

#include "BrakeAssemblyScene.hpp"

using namespace brake_assembly;

BrakeAssemblyScene::BrakeAssemblyScene(void) {
	this->getRoot().setName("BrakeAssembly");

	// create hub
	graphics::SceneObject& hub = this->createNode("Hub");

	// create disk
	(void) this->createNode("Disk", &hub);

	// create bolts
	graphics::SceneObject& boltGroup = this->createNode("BoltGroup", &hub);
	this->createNode("Bolt_001", &boltGroup);
	this->createNode("Bolt_002", &boltGroup);
	this->createNode("Bolt_003", &boltGroup);
	this->createNode("Bolt_004", &boltGroup);
	this->createNode("Bolt_005", &boltGroup);

	// create caliper
	this->createNode("Caliper");
}
