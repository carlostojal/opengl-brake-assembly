///
/// Shader.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_SHADER_HPP
#define BRAKE_ASSEMBLY_SHADER_HPP

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>
#include <unordered_map>
#include <cstdint>
#include "Material.hpp"
#include "Light.hpp"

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
		 * @brief Check whether this program exposes an active uniform.
		 * @param name Uniform name.
		 * @return True if the uniform exists and is active. The program need not be bound.
		 */
		bool hasUniform(const std::string& name) const;

		/**
		 * @brief Deactivate the current shader program.
		 */
		static void unbind(void);

		/**
		 * @brief Set a matrix uniform in this shader program, which must be active.
		 * @param name Uniform name.
		 * @param matrix Matrix value.
		 */
		void setMat4(const std::string& name, const glm::mat4& matrix) const;

		/**
		 * @brief Upload a 3x3 matrix to the active program; inactive uniforms are ignored.
		 */
		void setMat3(const std::string& name, const glm::mat3& matrix) const;

		/**
		 * @brief Set a scalar uniform in this shader program, which must be active.
		 * @param name Uniform name.
		 * @param value Scalar value.
		 */
		void setFloat(const std::string& name, float value) const;

		/**
		 * @brief Set a signed integer or sampler uniform, ignoring missing or inactive uniforms.
		 * @param name Uniform name.
		 * @param value Integer value; sampler uniforms receive a texture unit index.
		 */
		void setInt(const std::string& name, int value) const;

		/**
		 * @brief Upload active material uniforms, ignoring properties unused by this shader.
		 * Uniform names are material.baseColor, material.specularColor,
		 * material.shininess, material.ambientStrength and material.normalMode.
		 * Invoke the material's configureShader extension after uploading these common properties.
		 * @param material Surface properties to upload.
		 */
		void setMaterial(const Material& material) const;

		/**
		 * @brief Upload active light.direction, light.color and light.intensity uniforms.
		 * Properties unused by the shader are ignored.
		 * @param light Directional light to upload.
		 */
		void setLight(const Light& light) const;

		/**
		 * @brief Upload AmbientLightColor if the shader uses ambient lighting.
		 * @param color Scene ambient illumination color.
		 */
		void setAmbientLightColor(const glm::vec3& color) const;

		/**
		 * @brief Associate a uniform block with a buffer binding point without uploading data.
		 * @param name Uniform block name.
		 * @param binding Buffer binding point.
		 * @throws std::invalid_argument If the block is missing.
		 */
		void bindUniformBlock(const std::string& name, GLuint binding) const;

	private:
		/// OpenGL shader program identifier.
		GLuint program_;
		/// Uniform locations are stable for this linked program, including inactive uniforms (-1).
		mutable std::unordered_map<std::string, GLint> uniformLocations_;

		GLint uniformLocation(const std::string& name) const;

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
