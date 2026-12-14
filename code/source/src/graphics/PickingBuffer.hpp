///
/// PickingBuffer.hpp
/// Carlos Tojal (c) 2026
///

#ifndef BRAKE_ASSEMBLY_PICKING_BUFFER_HPP
#define BRAKE_ASSEMBLY_PICKING_BUFFER_HPP

#include "Scene.hpp"
#include "Shader.hpp"

#include <GL/glew.h>
#include <cstdint>

namespace brake_assembly::graphics {

	/**
	 * @class PickingBuffer
	 * @brief Owns an offscreen unsigned object-ID texture and a depth buffer for GPU picking.
	 */
	class PickingBuffer {
	public:
		/**
		 * @brief Construct an empty buffer. OpenGL resources are allocated on the first resize.
		 */
		PickingBuffer(void);

		/**
		 * @brief Release resources while the owning OpenGL context is current.
		 */
		~PickingBuffer();

		/**
		 * @brief Disable copying of the owned framebuffer resources.
		 */
		PickingBuffer(const PickingBuffer&) = delete;

		/**
		 * @brief Disable copy assignment of the owned framebuffer resources.
		 */
		PickingBuffer& operator=(const PickingBuffer&) = delete;

		/**
		 * @brief Disable moving of the owned framebuffer resources.
		 */
		PickingBuffer(PickingBuffer&&) = delete;

		/**
		 * @brief Disable move assignment of the owned framebuffer resources.
		 */
		PickingBuffer& operator=(PickingBuffer&&) = delete;

		/**
		 * @brief Allocate attachments at framebuffer pixel resolution, reusing them if size is unchanged.
		 * @param width Positive framebuffer width in pixels.
		 * @param height Positive framebuffer height in pixels.
		 * @throws std::invalid_argument If dimensions are invalid or exceed OpenGL limits.
		 * @throws std::logic_error If no initialized OpenGL context is current.
		 * @throws std::runtime_error If framebuffer creation fails.
		 */
		void resize(int width, int height);

		/**
		 * @brief Render IDs on demand and read the nearest visible object at one pixel.
		 * Restore framebuffer, viewport, shader, depth, rasterization and pixel-pack state afterwards.
		 * @param scene Scene to render.
		 * @param shader Picking shader using the same Camera buffer binding as the scene.
		 * @param x Horizontal framebuffer pixel coordinate.
		 * @param y Vertical framebuffer pixel coordinate, measured from the bottom.
		 * @return Object ID, or 0 for background and out-of-bounds coordinates.
		 * @throws std::logic_error If resize has not allocated the buffer.
		 */
		std::uint32_t pick(const Scene& scene, const Shader& shader, int x, int y) const;

	private:
		/// Offscreen framebuffer identifier.
		GLuint framebuffer_;
		/// GL_R32UI texture storing one unsigned object ID per pixel.
		GLuint idTexture_;
		/// Depth renderbuffer selecting the nearest surface.
		GLuint depthBuffer_;
		/// Allocated framebuffer width in pixels.
		int width_;
		/// Allocated framebuffer height in pixels.
		int height_;

		/**
		 * @brief Delete the owned framebuffer and attachments and reset their dimensions.
		 */
		void cleanup(void) noexcept;
	};
}

#endif // BRAKE_ASSEMBLY_PICKING_BUFFER_HPP
