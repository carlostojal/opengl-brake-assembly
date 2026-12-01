///
/// Material.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_MATERIAL_HPP
#define BRAKE_ASSEMBLY_MATERIAL_HPP

#include <glm/glm.hpp>

namespace brake_assembly::graphics {

	/**
	 * @class Material
	 * @brief Surface properties shared by lighting shaders, independent of OpenGL resources.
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

	private:
		/// Surface base color used by diffuse and Gooch shading.
		glm::vec3 baseColor_;
		/// Color and strength of specular reflection.
		glm::vec3 specularColor_;
		/// Blinn-Phong specular exponent.
		float shininess_;
		/// Ambient lighting coefficient.
		float ambientStrength_;

		/**
		 * @brief Check whether a color has finite components in [0, 1].
		 * @param color Color to check.
		 * @return True if all components are valid.
		 */
		static bool isValidColor(const glm::vec3& color);
	};
}

#endif // BRAKE_ASSEMBLY_MATERIAL_HPP
