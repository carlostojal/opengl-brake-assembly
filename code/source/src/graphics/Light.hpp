///
/// Light.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_LIGHT_HPP
#define BRAKE_ASSEMBLY_LIGHT_HPP

#include <glm/glm.hpp>

namespace brake_assembly::graphics {

	/**
	 * @class Light
	 * @brief Directional light data, independent of OpenGL resources.
	 */
	class Light {
	public:
		/**
		 * @brief Construct a directional light.
		 * @param direction Nonzero world-space ray direction. Defaults to -Z.
		 * @param color Light color with components in [0, 1]. Defaults to white.
		 * @param intensity Nonnegative light intensity. Defaults to 1.
		 * @throws std::invalid_argument If any property is non-finite or outside its range.
		 */
		explicit Light(const glm::vec3& direction = glm::vec3(0.0f, 0.0f, -1.0f),
			const glm::vec3& color = glm::vec3(1.0f), float intensity = 1.0f);

		/**
		 * @brief Get the normalized direction in which light rays travel.
		 * @return World-space ray direction.
		 */
		const glm::vec3& getDirection(void) const;

		/**
		 * @brief Set and normalize the world-space ray direction.
		 * @param direction Finite, nonzero direction vector.
		 * @throws std::invalid_argument If the direction is zero or non-finite.
		 */
		void setDirection(const glm::vec3& direction);

		/**
		 * @brief Get the light color.
		 * @return Const reference to the light color.
		 */
		const glm::vec3& getColor(void) const;

		/**
		 * @brief Set the light color.
		 * @param color Finite color with components in [0, 1].
		 * @throws std::invalid_argument If the color is non-finite or outside its range.
		 */
		void setColor(const glm::vec3& color);

		/**
		 * @brief Get the light intensity.
		 * @return Light intensity.
		 */
		float getIntensity(void) const;

		/**
		 * @brief Set the light intensity. Zero disables direct lighting.
		 * @param intensity Finite, nonnegative intensity.
		 * @throws std::invalid_argument If the intensity is negative or non-finite.
		 */
		void setIntensity(float intensity);

	private:
		/// Normalized world-space direction in which rays travel.
		glm::vec3 direction_;
		/// RGB light color, independent of intensity.
		glm::vec3 color_;
		/// Direct lighting intensity multiplier.
		float intensity_;
	};
}

#endif // BRAKE_ASSEMBLY_LIGHT_HPP
