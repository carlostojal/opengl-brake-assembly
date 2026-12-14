///
/// IMeshLoader.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_I_MESH_LOADER_HPP
#define BRAKE_ASSEMBLY_I_MESH_LOADER_HPP

#include "Mesh.hpp"

#include <memory>
#include <string>

namespace brake_assembly::graphics {

	/**
	 * @class IMeshLoader
	 * @brief Abstract interface for loading a single mesh.
	 */
	class IMeshLoader {
	public:
		/**
		 * @brief Destroy a loader through the abstract interface.
		 */
		virtual ~IMeshLoader();

		/**
		 * @brief Load one mesh and upload it to the current OpenGL context.
		 * @param path Mesh file path.
		 * @return Shared ownership of the uploaded mesh.
		 * @throws std::runtime_error If loading fails or the file does not contain one triangle mesh.
		 * @throws std::logic_error If no initialized OpenGL context is current.
		 */
		virtual std::shared_ptr<Mesh> load(const std::string& path) const = 0;
	};
}

#endif // BRAKE_ASSEMBLY_I_MESH_LOADER_HPP
