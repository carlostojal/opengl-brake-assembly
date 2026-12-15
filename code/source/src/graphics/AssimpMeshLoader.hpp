///
/// AssimpMeshLoader.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_ASSIMP_MESH_LOADER_HPP
#define BRAKE_ASSEMBLY_ASSIMP_MESH_LOADER_HPP

#include "IMeshLoader.hpp"

namespace brake_assembly::graphics {

	/**
	 * @class AssimpMeshLoader
	 * @brief Loads a single mesh using Assimp without exposing Assimp types.
	 */
	class AssimpMeshLoader : public IMeshLoader {
	public:
		/**
		 * @brief Import one mesh with Assimp and upload it to the current OpenGL context.
		 * Calculate tangent directions and handedness when UV coordinates are available.
		 * @param path Mesh file path.
		 * @return Shared ownership of the uploaded mesh.
		 * @throws std::runtime_error If loading fails or the file does not contain one triangle mesh.
		 * @throws std::logic_error If no initialized OpenGL context is current.
		 */
		std::shared_ptr<Mesh> load(const std::string& path) const override;
	};
}

#endif // BRAKE_ASSEMBLY_ASSIMP_MESH_LOADER_HPP
