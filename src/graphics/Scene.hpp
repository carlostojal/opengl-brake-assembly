///
/// Scene.hpp
/// Carlos Tojal (c) 2026
///

#ifndef __BRAKE_ASSEMBLY_SCENE_HPP__
#define __BRAKE_ASSEMBLY_SCENE_HPP__

#include "SceneObject.hpp"
#include "Camera.hpp"

#include <vector>
#include <memory>

namespace brake_assembly::graphics {

	/**
	 * @class Scene
	 * @brief Represents the scene.
	 */
	class Scene {

	public:
		/**
		 * @brief Construct an empty scene with a root node named Root and identifier 0.
		 */
		Scene(void);

		/**
		 * @brief Get the root node.
		 * @return Root node.
		 */
		SceneObject& getRoot(void);

		/**
		 * @brief Create a node in the scene.
		 * @param name Node name.
		 * @param parent Parent node belonging to this scene, or nullptr for the root.
		 * @return Created scene node. Its lifetime is managed by the scene.
		 * @throws std::invalid_argument If the parent does not belong to this scene.
		 * @throws std::overflow_error If no more node identifiers are available.
		 */
		SceneObject& createNode(const std::string& name, SceneObject* parent = nullptr);

		/**
		 * @brief Find a node by its identifier.
		 * @param id Node identifier.
		 * @return Pointer to node, including the root, or nullptr if not found.
		 */
		SceneObject* findNodeByID(std::uint64_t id);

		/**
		 * @brief Find a node by its name.
		 * @param name Node name.
		 * @return Pointer to the first matching node, including the root, or nullptr.
		 */
		SceneObject* findNodeByName(const std::string& name);

		/**
		 * @brief Replace the shader of the root and all currently owned scene nodes.
		 * Later per-object assignments remain possible. New nodes do not inherit this shader.
		 * @param shader Shader to assign, or nullptr to disable drawing existing objects.
		 */
		void setShaderForAll(const std::shared_ptr<Shader>& shader);

		/**
		 * @brief Select the camera bound before rendering the scene.
		 * @param camera Shared camera, or nullptr to use externally configured camera data.
		 */
		void setCamera(const std::shared_ptr<Camera>& camera);

		/**
		 * @brief Get the active scene camera.
		 * @return Shared camera pointer, or nullptr if no camera is assigned.
		 */
		const std::shared_ptr<Camera>& getCamera(void) const;

		/**
		 * @brief Render the root and its descendants in depth-first order.
		 * Update the assigned camera aspect ratio from the viewport and bind its buffer.
		 */
		void render(void) const;

	private:

		/// Last assigned node/object identifier.
		std::uint64_t last_node_id_;

		/// Root scene node.
		SceneObject root_;

		/// Vector of objects in scene.
		std::vector<std::unique_ptr<SceneObject>> nodes_;

		/// Camera whose view and projection matrices are used by the scene shaders.
		std::shared_ptr<Camera> camera_;

		/**
		 * @brief Render a node and recursively render its children.
		 * @param node Node to render.
		 */
		void renderNode(const SceneObject& node) const;
	};
}

#endif // __BRAKE_ASSEMBLY_SCENE_HPP__
