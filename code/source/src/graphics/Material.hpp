///
/// Material.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_MATERIAL_HPP
#define BRAKE_ASSEMBLY_MATERIAL_HPP

#include <glm/glm.hpp>
#include <memory>
#include <string>
#include <vector>
#include "Texture.hpp"
#include "Sampler.hpp"

namespace brake_assembly::graphics {

	class Shader;

	/**
	 * @brief Source of the surface normal used by the Blinn-Phong shader.
	 * Values match material.normalMode in blinn-phong-fs.glsl.
	 */
	enum class NormalMode {
		Mesh = 0,
		NormalMap = 1
	};

	/**
	 * @brief Texture and optional sampler assigned to one shader uniform and texture unit.
	 */
	struct TextureBinding {
		std::shared_ptr<Texture> texture;
		std::shared_ptr<Sampler> sampler;
		std::string uniformName;
		GLuint unit;
	};

	/**
	 * @class Material
	 * @brief Surface properties and shared texture resources used by rendering shaders.
	 */
	class Material {
	public:
		/**
		 * @brief Construct a material with base and specular colors and lighting coefficients.
		 * @param baseColor Surface color with components in [0, 1]. Defaults to white.
		 * @param specularColor Specular reflection color with components in [0, 1].
		 * @param shininess Positive Blinn-Phong specular exponent. Defaults to 32.
		 * @param ambientStrength Ambient coefficient in [0, 1]. Defaults to 0.1.
		 * @throws std::invalid_argument If any property is non-finite or outside its range.
		 */
		Material(const glm::vec3& baseColor = glm::vec3(1.0f),
			const glm::vec3& specularColor = glm::vec3(0.5f),
			float shininess = 32.0f, float ambientStrength = 0.1f);

		/// Release derived materials correctly through a base pointer.
		virtual ~Material() = default;

		/**
		 * @brief Apply optional shader-specific properties after the common material uniforms.
		 * The base implementation does nothing. Shader::setMaterial invokes this automatically.
		 * Overrides must ignore shader programs that do not support their effect.
		 * @param shader Active shader program receiving material properties.
		 */
		virtual void configureShader(const Shader& shader) const;

		/**
		 * @brief Get the surface base color.
		 * @return Const reference to the base color.
		 */
		const glm::vec3& getBaseColor(void) const;

		/**
		 * @brief Set the surface base color.
		 * @param color Finite color with components in [0, 1].
		 * @throws std::invalid_argument If the color is outside its range or non-finite.
		 */
		void setBaseColor(const glm::vec3& color);

		/**
		 * @brief Get the specular reflection color.
		 * @return Const reference to the specular color.
		 */
		const glm::vec3& getSpecularColor(void) const;

		/**
		 * @brief Set the specular reflection color.
		 * @param color Finite color with components in [0, 1].
		 * @throws std::invalid_argument If the color is outside its range or non-finite.
		 */
		void setSpecularColor(const glm::vec3& color);

		/**
		 * @brief Get the Blinn-Phong specular exponent.
		 * @return Shininess value.
		 */
		float getShininess(void) const;

		/**
		 * @brief Set the Blinn-Phong specular exponent.
		 * @param shininess Finite, positive exponent. Higher values produce narrower highlights.
		 * @throws std::invalid_argument If the exponent is non-finite or not positive.
		 */
		void setShininess(float shininess);

		/**
		 * @brief Get the ambient lighting coefficient.
		 * @return Ambient strength.
		 */
		float getAmbientStrength(void) const;

		/**
		 * @brief Set the ambient lighting coefficient.
		 * @param strength Finite ambient coefficient in [0, 1].
		 * @throws std::invalid_argument If the coefficient is non-finite or outside its range.
		 */
		void setAmbientStrength(float strength);

		/**
		 * @brief Select the source of the surface normal. Defaults to the mesh normal.
		 * NormalMap requires a texture binding named NormalMap and mesh UVs and tangents.
		 * @param mode Mesh normals or a tangent-space normal map.
		 * @throws std::invalid_argument If the mode is not recognized.
		 */
		void setNormalMode(NormalMode mode);

		/**
		 * @brief Get the source of the surface normal.
		 * @return Normal mode used by Blinn-Phong lighting.
		 */
		NormalMode getNormalMode(void) const;

		/**
		 * @brief Set tangent-space normal map strength. Defaults to 1; 0 disables its relief.
		 * @param strength Finite, nonnegative multiplier for the sampled normal's X and Y components.
		 * @throws std::invalid_argument If the strength is negative or non-finite.
		 */
		void setNormalMapStrength(float strength);

		/**
		 * @brief Get tangent-space normal map strength.
		 * @return Nonnegative strength multiplier.
		 */
		float getNormalMapStrength(void) const;

		/**
		 * @brief Add a texture binding, replacing any binding with the same uniform name.
		 * @param binding Non-null texture, optional sampler, nonempty uniform and unique unit.
		 * @throws std::invalid_argument If the binding is invalid or another uniform uses its unit.
		 */
		void setTexture(const TextureBinding& binding);

		/**
		 * @brief Remove a texture association, ignoring names that are not assigned.
		 * @param uniformName Shader sampler uniform name.
		 */
		void removeTexture(const std::string& uniformName);

		/**
		 * @brief Get the material's texture associations.
		 * @return Read-only texture bindings.
		 */
		const std::vector<TextureBinding>& getTextureBindings(void) const;

		/**
		 * @brief Bind textures and samplers and upload active sampler uniforms.
		 * Missing uniforms are ignored so a material can be shared by different shaders.
		 * A null sampler binds sampler 0, using the texture's own parameters.
		 * The caller must call unbindTextures after drawing; SceneObject::render does this automatically.
		 * @param shader Active shader program.
		 * @throws std::invalid_argument If a texture unit exceeds the OpenGL limit.
		 */
		void bindTextures(const Shader& shader) const;

		/**
		 * @brief Unbind textures and samplers from the units used by this material.
		 * Call after bindTextures and drawing. Finish with texture unit 0 active.
		 * Previous external bindings are not restored.
		 */
		void unbindTextures(void) const;

	private:
		/// Shared textures and samplers, with shader uniform names and texture units.
		std::vector<TextureBinding> textures_;

		/// Surface base color used by diffuse and Gooch shading.
		glm::vec3 baseColor_;
		/// Color and strength of specular reflection.
		glm::vec3 specularColor_;
		/// Blinn-Phong specular exponent.
		float shininess_;
		/// Ambient lighting coefficient.
		float ambientStrength_;
		/// Normal source uploaded for every draw to prevent state leaking between materials.
		NormalMode normalMode_ = NormalMode::Mesh;
		/// Strength of the tangent-space normal map, used only in NormalMap mode.
		float normalMapStrength_ = 1.0f;

		/**
		 * @brief Check whether a color has finite components in [0, 1].
		 * @param color Color to check.
		 * @return True if all components are valid.
		 */
		static bool isValidColor(const glm::vec3& color);
	};
}

#endif // BRAKE_ASSEMBLY_MATERIAL_HPP
