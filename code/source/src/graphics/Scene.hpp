///
/// Scene.hpp
/// Carlos Tojal (c) 2026
///

#ifndef __BRAKE_ASSEMBLY_SCENE_HPP__
#define __BRAKE_ASSEMBLY_SCENE_HPP__

#include "SceneObject.hpp"
#include "Camera.hpp"
#include "Light.hpp"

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
		SceneObject* findNodeByID(std::uint32_t id);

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
		 * @brief Assign the directional light used by the scene shaders.
		 * @param light Shared light, or nullptr to disable direct lighting.
		 */
		void setLight(const std::shared_ptr<Light>& light);

		/**
		 * @brief Get the scene directional light.
		 * @return Shared light pointer, or nullptr if direct lighting is disabled.
		 */
		const std::shared_ptr<Light>& getLight(void) const;

		/**
		 * @brief Set ambient illumination independently of the directional light.
		 * @param color Finite, nonnegative RGB illumination. Defaults to white.
		 * @throws std::invalid_argument If a component is negative or non-finite.
		 */
		void setAmbientLightColor(const glm::vec3& color);

		/**
		 * @brief Get the scene ambient illumination color.
		 * @return Const reference to the ambient illumination color.
		 */
		const glm::vec3& getAmbientLightColor(void) const;

		/**
		 * @brief Render the root and its descendants in depth-first order.
		 * Update the assigned camera aspect ratio from the viewport and bind its buffer.
		 * Write drawable node IDs (0 to 255) into the framebuffer's 8-bit stencil buffer.
		 * The caller must clear depth and stencil before rendering; stencil testing ends disabled.
		 * @throws std::overflow_error If a drawable node ID exceeds 255.
		 */
		void render(void) const;

		/**
		 * @brief Invoke update callbacks in depth-first order, including nodes without meshes.
		 * Callbacks may change transforms but must not modify the hierarchy during traversal.
		 * @param elapsedSeconds Finite, nonnegative frame time in seconds.
		 * @throws std::invalid_argument If the elapsed time is invalid.
		 */
		void update(double elapsedSeconds);

	private:

		/// Last assigned node/object identifier.
		std::uint32_t last_node_id_;

		/// Root scene node.
		SceneObject root_;

		/// Vector of objects in scene.
		std::vector<std::unique_ptr<SceneObject>> nodes_;

		/// Camera whose view and projection matrices are used by the scene shaders.
		std::shared_ptr<Camera> camera_;

		/// Directional light whose data is uploaded before drawing each object.
		std::shared_ptr<Light> light_;
		/// Ambient illumination, independent of direct light intensity.
		glm::vec3 ambientLightColor_;

		/**
		 * @brief Render a node and recursively render its children.
		 * @param node Node to render.
		 */
		void renderNode(const SceneObject& node) const;

		/**
		 * @brief Invoke a node's update callback and recursively update its children.
		 * @param node Current scene node.
		 * @param elapsedSeconds Elapsed frame time in seconds.
		 */
		void updateNode(SceneObject& node, double elapsedSeconds);

	};
}

#endif // __BRAKE_ASSEMBLY_SCENE_HPP__
