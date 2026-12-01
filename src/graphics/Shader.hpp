///
/// Shader.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_SHADER_HPP
#define BRAKE_ASSEMBLY_SHADER_HPP

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>

namespace brake_assembly::graphics {

	/**
	 * @class Shader
	 * @brief Owns an OpenGL program containing vertex and fragment shaders.
	 */
	class Shader {
	public:
		/**
		 * @brief Read, compile and link the shader files using the current OpenGL context.
		 * @param vertexPath Vertex shader file path.
		 * @param fragmentPath Fragment shader file path.
		 * @throws std::runtime_error If reading, compilation or linking fails.
		 * @throws std::logic_error If no initialized OpenGL context is current.
		 */
		Shader(const std::string& vertexPath, const std::string& fragmentPath);

		/**
		 * @brief Delete the shader program while the owning OpenGL context is current.
		 */
		~Shader();

		/**
		 * @brief Disable copying of the owned shader program.
		 */
		Shader(const Shader&) = delete;

		/**
		 * @brief Disable copy assignment of the owned shader program.
		 */
		Shader& operator=(const Shader&) = delete;

		/**
		 * @brief Disable moving of the owned shader program.
		 */
		Shader(Shader&&) = delete;

		/**
		 * @brief Disable move assignment of the owned shader program.
		 */
		Shader& operator=(Shader&&) = delete;

		/**
		 * @brief Activate the shader program.
		 */
		void bind(void) const;

		/**
		 * @brief Deactivate the current shader program.
		 */
		static void unbind(void);

		/**
		 * @brief Set a matrix uniform in this shader program, which must be active.
		 * @param name Uniform name.
		 * @param matrix Matrix value.
		 * @throws std::logic_error If this shader program is not active.
		 * @throws std::invalid_argument If the uniform is missing or inactive.
		 */
		void setMat4(const std::string& name, const glm::mat4& matrix) const;

		/**
		 * @brief Associate a uniform block with a buffer binding point without uploading data.
		 * @param name Uniform block name.
		 * @param binding Buffer binding point.
		 * @throws std::invalid_argument If the block is missing or the binding is invalid.
		 */
		void bindUniformBlock(const std::string& name, GLuint binding) const;

	private:
		/// OpenGL shader program identifier.
		GLuint program_;

		/**
		 * @brief Read the source code of a shader file.
		 * @param path Shader file path.
		 * @return Shader source code.
		 * @throws std::runtime_error If the file cannot be read.
		 */
		static std::string readSource(const std::string& path);

		/**
		 * @brief Compile a shader stage from a file.
		 * @param type OpenGL shader stage type.
		 * @param path Shader file path.
		 * @return Compiled shader identifier, owned by the caller.
		 * @throws std::runtime_error If reading or compilation fails.
		 */
		static GLuint compileShader(GLenum type, const std::string& path);
	};
}

#endif // BRAKE_ASSEMBLY_SHADER_HPP
