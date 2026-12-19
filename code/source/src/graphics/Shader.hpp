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
		 * @throws std::logic_error In debug builds, if this shader program is not active.
		 * @throws std::invalid_argument If the uniform is missing or inactive.
		 */
		void setMat4(const std::string& name, const glm::mat4& matrix) const;

		/**
		 * @brief Upload a 3x3 matrix to the active program; missing/inactive uniforms are rejected.
		 */
		void setMat3(const std::string& name, const glm::mat3& matrix) const;

		/**
		 * @brief Set a vector uniform in this shader program, which must be active.
		 * @param name Uniform name.
		 * @param vector Vector value.
		 * @throws std::logic_error In debug builds, if this shader program is not active.
		 * @throws std::invalid_argument If the uniform is missing or inactive.
		 */
		void setVec3(const std::string& name, const glm::vec3& vector) const;

		/**
		 * @brief Set a scalar uniform in this shader program, which must be active.
		 * @param name Uniform name.
		 * @param value Scalar value.
		 * @throws std::logic_error In debug builds, if this shader program is not active.
		 * @throws std::invalid_argument If the uniform is missing or inactive.
		 */
		void setFloat(const std::string& name, float value) const;

		/**
		 * @brief Set an unsigned integer uniform in this shader program, which must be active.
		 * @param name Uniform name.
		 * @param value Unsigned 32-bit value.
		 * @throws std::logic_error In debug builds, if this shader program is not active.
		 * @throws std::invalid_argument If the uniform is missing or inactive.
		 */
		void setUInt(const std::string& name, std::uint32_t value) const;

		/**
		 * @brief Set a signed integer or sampler uniform, ignoring missing or inactive uniforms.
		 * @param name Uniform name.
		 * @param value Integer value; sampler uniforms receive a texture unit index.
		 * @throws std::logic_error In debug builds, if this shader program is not active.
		 */
		void setInt(const std::string& name, int value) const;

		/**
		 * @brief Upload active material uniforms, ignoring properties unused by this shader.
		 * Uniform names are material.baseColor, material.specularColor,
		 * material.shininess, material.ambientStrength, material.normalMode and material.normalMapStrength.
		 * Invoke the material's configureShader extension after uploading these common properties.
		 * @param material Surface properties to upload.
		 * @throws std::logic_error In debug builds, if this shader program is not active.
		 */
		void setMaterial(const Material& material) const;

		/**
		 * @brief Upload active light.direction, light.color and light.intensity uniforms.
		 * Properties unused by the shader are ignored.
		 * @param light Directional light to upload.
		 * @throws std::logic_error In debug builds, if this shader program is not active.
		 */
		void setLight(const Light& light) const;

		/**
		 * @brief Upload AmbientLightColor if the shader uses ambient lighting.
		 * @param color Scene ambient illumination color.
		 * @throws std::logic_error In debug builds, if this shader program is not active.
		 */
		void setAmbientLightColor(const glm::vec3& color) const;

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
		/// Uniform locations are stable for this linked program, including inactive uniforms (-1).
		mutable std::unordered_map<std::string, GLint> uniformLocations_;

		GLint uniformLocation(const std::string& name) const;

		/**
		 * @brief Check that this shader program is active before uploading uniforms.
		 * @throws std::logic_error In debug builds, if this shader program is not active.
		 */
		void requireBound(void) const;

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
