///
/// BrakeAssemblyScene.hpp
/// Carlos Tojal (c) 2026
///

#ifndef __BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_SCENE_HPP__
#define __BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_SCENE_HPP__

#include "graphics/Scene.hpp"

namespace brake_assembly {

	/**
	 * @class BrakeAssemblyScene
	 * @brief Brake assembly rendering scene.
	 */
	class BrakeAssemblyScene : public graphics::Scene {

	public:
		/**
		 * @brief Initialize the brake assembly scene.
		 * Configure component materials, Blinn-Phong shading, a directional light and a camera.
		 * Disk and Bolt are children of Hub. Caliper is a child of the scene root.
		 * A current OpenGL context and initialized GLEW are required.
		 * @throws std::runtime_error If loading meshes, compiling shaders or creating buffers fails.
		 */
		BrakeAssemblyScene(void);
	};
}

#endif // __BRAKE_ASSEMBLY_BRAKE_ASSEMBLY_SCENE_HPP__
