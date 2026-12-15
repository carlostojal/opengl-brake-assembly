///
/// Mesh.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_MESH_HPP
#define BRAKE_ASSEMBLY_MESH_HPP

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <vector>

namespace brake_assembly::graphics {

	struct MeshVertex {
		glm::vec3 position;
		glm::vec3 normal;
		glm::vec2 texcoord;
		/// Tangent direction and bitangent handedness for tangent-space normal mapping.
		glm::vec4 tangent = glm::vec4(0.0f);
	};

	/**
	 * @class Mesh
	 * @brief Owns the OpenGL buffers of an indexed triangle mesh.
	 */
	class Mesh {
	public:
		/**
		 * @brief Upload mesh data to the current OpenGL context.
		 * @param vertices Vertex positions, normals, texture coordinates and optional tangents.
		 * @param indices Triangle vertex indices.
		 * @throws std::invalid_argument If the mesh data is empty or invalid.
		 * @throws std::logic_error If no initialized OpenGL context is current.
		 * @throws std::runtime_error If buffer creation fails.
		 */
		Mesh(const std::vector<MeshVertex>& vertices, const std::vector<GLuint>& indices);

		/**
		 * @brief Release the buffers. The owning OpenGL context must be current.
		 */
		~Mesh();

		/**
		 * @brief Disable copying of owned OpenGL resources.
		 */
		Mesh(const Mesh&) = delete;

		/**
		 * @brief Disable copy assignment of owned OpenGL resources.
		 */
		Mesh& operator=(const Mesh&) = delete;

		/**
		 * @brief Disable moving. Meshes are shared through smart pointers.
		 */
		Mesh(Mesh&&) = delete;

		/**
		 * @brief Disable move assignment of owned OpenGL resources.
		 */
		Mesh& operator=(Mesh&&) = delete;

		/**
		 * @brief Draw the mesh using the active shader and its current uniforms.
		 */
		void draw(void) const;

		/**
		 * @brief Get the number of indices uploaded to the GPU.
		 * @return Index count.
		 */
		GLsizei getIndexCount(void) const;

	private:
		/// Vertex array object storing vertex attributes and the index buffer binding.
		GLuint vao_;
		/// Vertex buffer object storing positions, normals and texture coordinates.
		GLuint vbo_;
		/// Element buffer object storing triangle vertex indices.
		GLuint ebo_;
		GLsizei indexCount_;

		/**
		 * @brief Release owned vertex array and buffer objects.
		 */
		void cleanup(void) noexcept;
	};
}

#endif // BRAKE_ASSEMBLY_MESH_HPP
