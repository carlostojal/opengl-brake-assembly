///
/// Sampler.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_SAMPLER_HPP
#define BRAKE_ASSEMBLY_SAMPLER_HPP

#include <GL/glew.h>

namespace brake_assembly::graphics {

	/**
	 * @class Sampler
	 * @brief Owns reusable OpenGL texture filtering and wrapping parameters.
	 */
	class Sampler {
	public:
		/**
		 * @brief Create a sampler without changing texture-unit bindings.
		 * @param minFilter GL_NEAREST or GL_LINEAR. Defaults to GL_LINEAR.
		 * @param magFilter GL_NEAREST or GL_LINEAR.
		 * @param wrapS Horizontal wrapping: repeat, mirrored repeat, edge or border clamp.
		 * @param wrapT Vertical wrapping, with the same supported values as wrapS.
		 * @throws std::invalid_argument If a parameter is unsupported.
		 * @throws std::logic_error If no initialized OpenGL context is current.
		 * @throws std::runtime_error If sampler creation fails.
		 */
		Sampler(GLenum minFilter = GL_LINEAR, GLenum magFilter = GL_LINEAR,
			GLenum wrapS = GL_REPEAT, GLenum wrapT = GL_REPEAT);

		/// Release the sampler while the owning OpenGL context is current.
		~Sampler();

		/// Disable copying and moving of owned resources; share samplers using smart pointers.
		Sampler(const Sampler&) = delete;
		Sampler& operator=(const Sampler&) = delete;
		Sampler(Sampler&&) = delete;
		Sampler& operator=(Sampler&&) = delete;

		/**
		 * @brief Get the owned OpenGL sampler identifier.
		 * @return Sampler identifier.
		 */
		GLuint getID(void) const;

	private:
		/// Owned sampler identifier.
		GLuint id_;
	};
}

#endif // BRAKE_ASSEMBLY_SAMPLER_HPP
