///
/// SceneObject.hpp
/// Carlos Tojal (c) 2026
///

#ifndef __BRAKE_ASSEMBLY_SCENE_OBJECT_HPP__
#define __BRAKE_ASSEMBLY_SCENE_OBJECT_HPP__

#include <functional>
#include <cstdint>
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <memory>
#include "Mesh.hpp"
#include "Shader.hpp"
#include "Material.hpp"

namespace brake_assembly::graphics {

	/**
	 * @class SceneObject
	 * @brief Represents an object (renderable or not) belonging to a scene.
	 * Relates to a parent and can have children. This system can be used to compose kinematics.
	 */
	class SceneObject {

	public:
		using ClickCallback = std::function<void()>;
		using ScrollCallback = std::function<void(double)>;
		using UpdateCallback = std::function<void(double)>;

		/// Optional left mouse press handler.
		ClickCallback onClick;
		/// Optional release handler, called on the object that received the press.
		ClickCallback onRelease;
		/// Optional vertical scroll handler. Its presence consumes the scroll.
		ScrollCallback onScroll;
		/// Optional per-frame handler, receiving elapsed time in seconds.
		UpdateCallback onUpdate;

		/**
		 * @brief Construct an object with the given identifier and identity transform.
		 * @param id Object identifier. Defaults to 0.
		 */
		explicit SceneObject(std::uint32_t id = 0);

		/**
		 * @brief Detach the object and its children without deleting them.
		 */
		virtual ~SceneObject();

		/**
		 * @brief Disable copying to preserve hierarchy links.
		 */
		SceneObject(const SceneObject&) = delete;

		/**
		 * @brief Disable copy assignment to preserve identifiers and hierarchy links.
		 */
		SceneObject& operator=(const SceneObject&) = delete;

		/**
		 * @brief Disable moving to preserve pointers held by parents and children.
		 */
		SceneObject(SceneObject&&) = delete;

		/**
		 * @brief Disable move assignment to preserve hierarchy pointers.
		 */
		SceneObject& operator=(SceneObject&&) = delete;

		/**
		 * @brief Get the object identifier.
		 * @return Object identifier.
		 */
		std::uint32_t getID(void) const;

		/**
		 * @brief Get the object name.
		 * @return Object name.
		 */
		const std::string& getName(void) const;

		/**
		 * @brief Set the object name.
		 * @param name Object name.
		 */
		void setName(const std::string& name);

		/**
		 * @brief Get non-const pointer to parent.
		 * @return Non-const pointer to parent.
		 */
		SceneObject* getParent(void);

		/**
		 * @brief Get const pointer to parent.
		 * @return Const pointer to parent.
		 */
		const SceneObject* getConstParent(void) const;

		/**
		 * @brief Get non-const reference to children.
		 * @return Non-const vector of children.
		 */
		std::vector<SceneObject*>& getChildren(void);

		/**
		 * @brief Get const reference to children.
		 * @return Const vector of children.
		 */
		const std::vector<SceneObject*>& getConstChildren(void) const;

		/**
		 * @brief Set the parent without changing the local transform.
		 * @param parent Parent node, or nullptr to detach the object.
		 * @throws std::invalid_argument If the relationship would create a cycle.
		 */
		void setParent(SceneObject* parent);

		/**
		 * @brief Attach a child, removing it from its previous parent.
		 * @param child Non-null pointer to the child node.
		 * @throws std::invalid_argument If child is null or would create a cycle.
		 */
		void addChild(SceneObject* child);

		/**
		 * @brief Detach a child without deleting it or changing its local transform.
		 * @param child Child node to detach. Null or unrelated nodes are ignored.
		 */
		void removeChild(SceneObject* child);

		/**
		 * @brief Get the object rotation relative to its parent.
		 * @return Const reference to the rotation quaternion.
		 */
		const glm::quat& getRotation(void) const;

		/**
		 * @brief Set and normalize the object rotation relative to its parent.
		 * @param rotation Finite, nonzero rotation quaternion.
		 * @throws std::invalid_argument If the quaternion is zero or non-finite.
		 */
		void setRotationQuat(const glm::quat& rotation);

		/**
		 * @brief Set the object rotation relative to its parent using Euler angles.
		 * @param rotationDegrees Rotation angles around X, Y and Z in degrees.
		 * Rotations are composed as Rz * Ry * Rx, matching the A3 convention.
		 * @throws std::invalid_argument If any angle is non-finite.
		 */
		void setRotationEuler(const glm::vec3& rotationDegrees);

		/**
		 * @brief Get the object position relative to its parent.
		 * @return Const reference to the position vector.
		 */
		const glm::vec3& getPosition(void) const;

		/**
		 * @brief Set the object position relative to its parent.
		 * @param position Position vector.
		 */
		void setPosition(const glm::vec3& position);

		/**
		 * @brief Get the object transform relative to its parent.
		 * @return Local transformation matrix, computed as translation * rotation.
		 */
		glm::mat4 getLocalTransform(void) const;

		/**
		 * @brief Get the object transform in world coordinates.
		 * @return Transformation matrix including all ancestor transforms.
		 */
		glm::mat4 getWorldTransform(void) const;

		/**
		 * @brief Upload ModelMatrix, optional view-space NormalMatrix, material properties and draw the mesh.
		 * The scene must bind this object's shader before calling render.
		 * Bind material textures and samplers for this draw, then unbind them and activate texture unit 0.
		 * Objects without a mesh or an assigned shader draw nothing.
		 * Child traversal is managed by the scene.
		 */
		virtual void render(const glm::mat4& viewMatrix = glm::mat4(1.0f)) const;

		/**
		 * @brief Associate shared mesh geometry with this object.
		 * @param mesh Mesh to draw, or nullptr for an empty scene node.
		 */
		void setMesh(const std::shared_ptr<Mesh>& mesh);

		/**
		 * @brief Get the geometry associated with this object.
		 * @return Shared mesh pointer, or nullptr if the object has no mesh.
		 */
		const std::shared_ptr<Mesh>& getMesh(void) const;

		/**
		 * @brief Assign the shader used to draw this object.
		 * @param shader Shared shader program, or nullptr to disable drawing this object.
		 * The shader must provide ModelMatrix and use the scene camera buffer convention.
		 */
		void setShader(const std::shared_ptr<Shader>& shader);

		/**
		 * @brief Get the shader assigned to this object.
		 * @return Shared shader pointer, or nullptr if no shader is assigned.
		 */
		const std::shared_ptr<Shader>& getShader(void) const;

		/**
		 * @brief Assign the surface material used to draw this object.
		 * @param material Shared material, or nullptr to use the default white material.
		 */
		void setMaterial(const std::shared_ptr<Material>& material);

		/**
		 * @brief Get the material assigned to this object.
		 * @return Shared material pointer, or nullptr when the default material is used.
		 */
		const std::shared_ptr<Material>& getMaterial(void) const;

	protected:

		/// Object identifier.
		std::uint32_t id_;

		/// Object name.
		std::string name_;

		/// Parent node.
		SceneObject* parent_;

		/// Array of children nodes.
		std::vector<SceneObject*> children_;


		/// Object rotation relative to parent.
		glm::quat rotation_;

		/// Object translation relative to parent.
		glm::vec3 position_;

		/// Optional geometry, shared by objects using the same mesh.
		std::shared_ptr<Mesh> mesh_;

		/// Optional shader program, shared by objects using the same shader.
		std::shared_ptr<Shader> shader_;

		/// Optional surface properties, shared by objects using the same material.
		std::shared_ptr<Material> material_;
	};
}

#endif // __BRAKE_ASSEMBLY_SCENE_OBJECT_HPP__
