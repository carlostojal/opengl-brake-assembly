///
/// PickingBuffer.cpp
/// Carlos Tojal (c) 2026
///

#include "PickingBuffer.hpp"

#include <GLFW/glfw3.h>
#include <stdexcept>

using namespace brake_assembly::graphics;

namespace {
	/**
	 * @brief Restore drawing and readback state even if the picking pass throws.
	 */
	class PickingState {
	public:
		/**
		 * @brief Capture the OpenGL state modified by a picking pass.
		 */
		PickingState();

		/**
		 * @brief Restore captured OpenGL state.
		 */
		~PickingState();

	private:
		GLint drawFramebuffer_;
		GLint readFramebuffer_;
		GLint viewport_[4];
		GLint program_;
		GLint depthFunction_;
		GLboolean depthMask_;
		GLdouble clearDepth_;
		GLboolean colorMask_[4];
		GLint polygonMode_[2];
		GLint packBuffer_;
		const GLenum packParameters_[5];
		GLint packValues_[5];
		const GLenum capabilities_[8];
		GLboolean capabilityValues_[8];
	};

	PickingState::PickingState()
		: packParameters_{GL_PACK_ALIGNMENT, GL_PACK_ROW_LENGTH, GL_PACK_SKIP_PIXELS,
			GL_PACK_SKIP_ROWS, GL_PACK_SWAP_BYTES},
		  capabilities_{GL_DEPTH_TEST, GL_BLEND, GL_SCISSOR_TEST, GL_MULTISAMPLE,
			GL_STENCIL_TEST, GL_COLOR_LOGIC_OP, GL_RASTERIZER_DISCARD, GL_POLYGON_OFFSET_FILL} {
		glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &this->drawFramebuffer_);
		glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &this->readFramebuffer_);
		glGetIntegerv(GL_VIEWPORT, this->viewport_);
		glGetIntegerv(GL_CURRENT_PROGRAM, &this->program_);
		glGetIntegerv(GL_DEPTH_FUNC, &this->depthFunction_);
		glGetBooleanv(GL_DEPTH_WRITEMASK, &this->depthMask_);
		glGetDoublev(GL_DEPTH_CLEAR_VALUE, &this->clearDepth_);
		glGetBooleani_v(GL_COLOR_WRITEMASK, 0, this->colorMask_);
		glGetIntegerv(GL_POLYGON_MODE, this->polygonMode_);
		glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING, &this->packBuffer_);
		for(int i = 0; i < 5; ++i) {
			glGetIntegerv(this->packParameters_[i], &this->packValues_[i]);
		}
		for(int i = 0; i < 8; ++i) {
			this->capabilityValues_[i] = glIsEnabled(this->capabilities_[i]);
		}
	}

	PickingState::~PickingState() {
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, this->drawFramebuffer_);
		glBindFramebuffer(GL_READ_FRAMEBUFFER, this->readFramebuffer_);
		glViewport(this->viewport_[0], this->viewport_[1], this->viewport_[2], this->viewport_[3]);
		glUseProgram(this->program_);
		glDepthFunc(this->depthFunction_);
		glDepthMask(this->depthMask_);
		glClearDepth(this->clearDepth_);
		glColorMaski(0, this->colorMask_[0], this->colorMask_[1], this->colorMask_[2], this->colorMask_[3]);
		glPolygonMode(GL_FRONT_AND_BACK, this->polygonMode_[0]);
		glBindBuffer(GL_PIXEL_PACK_BUFFER, this->packBuffer_);
		for(int i = 0; i < 5; ++i) {
			glPixelStorei(this->packParameters_[i], this->packValues_[i]);
		}
		for(int i = 0; i < 8; ++i) {
			if(this->capabilityValues_[i]) {
				glEnable(this->capabilities_[i]);
			} else {
				glDisable(this->capabilities_[i]);
			}
		}
	}
}

PickingBuffer::PickingBuffer(void)
	: framebuffer_(0), idTexture_(0), depthBuffer_(0), width_(0), height_(0) {}

PickingBuffer::~PickingBuffer() {
	this->cleanup();
}

void PickingBuffer::cleanup(void) noexcept {
	if(this->framebuffer_) {
		glDeleteFramebuffers(1, &this->framebuffer_);
		this->framebuffer_ = 0;
	}
	if(this->idTexture_) {
		glDeleteTextures(1, &this->idTexture_);
		this->idTexture_ = 0;
	}
	if(this->depthBuffer_) {
		glDeleteRenderbuffers(1, &this->depthBuffer_);
		this->depthBuffer_ = 0;
	}
	this->width_ = 0;
	this->height_ = 0;
}

void PickingBuffer::resize(int width, int height) {
	if(width <= 0 || height <= 0) {
		throw std::invalid_argument("Picking buffer dimensions must be positive.");
	}
	if(width == this->width_ && height == this->height_) {
		return;
	}
	if(!glfwGetCurrentContext() || !glGenFramebuffers) {
		throw std::logic_error("Picking buffer requires a current OpenGL context and initialized GLEW.");
	}
	GLint maxTextureSize = 0;
	GLint maxRenderbufferSize = 0;
	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTextureSize);
	glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &maxRenderbufferSize);
	if(width > maxTextureSize || height > maxTextureSize ||
		width > maxRenderbufferSize || height > maxRenderbufferSize) {
		throw std::invalid_argument("Picking buffer dimensions exceed OpenGL limits.");
	}

	GLuint framebuffer = 0;
	GLuint texture = 0;
	GLuint depth = 0;
	glGenFramebuffers(1, &framebuffer);
	glGenTextures(1, &texture);
	glGenRenderbuffers(1, &depth);
	if(!framebuffer || !texture || !depth) {
		glDeleteFramebuffers(1, &framebuffer);
		glDeleteTextures(1, &texture);
		glDeleteRenderbuffers(1, &depth);
		throw std::runtime_error("Failed to allocate picking buffer resources.");
	}

	GLint previousDraw = 0;
	GLint previousRead = 0;
	GLint previousTexture = 0;
	GLint previousRenderbuffer = 0;
	GLint previousUnpackBuffer = 0;
	glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previousDraw);
	glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previousRead);
	glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture);
	glGetIntegerv(GL_RENDERBUFFER_BINDING, &previousRenderbuffer);
	glGetIntegerv(GL_PIXEL_UNPACK_BUFFER_BINDING, &previousUnpackBuffer);
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	glBindTexture(GL_TEXTURE_2D, texture);
	glBindBuffer(GL_PIXEL_UNPACK_BUFFER, 0);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_R32UI, width, height, 0, GL_RED_INTEGER, GL_UNSIGNED_INT, nullptr);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
	glBindRenderbuffer(GL_RENDERBUFFER, depth);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth);
	glDrawBuffer(GL_COLOR_ATTACHMENT0);
	glReadBuffer(GL_COLOR_ATTACHMENT0);
	const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, previousDraw);
	glBindFramebuffer(GL_READ_FRAMEBUFFER, previousRead);
	glBindTexture(GL_TEXTURE_2D, previousTexture);
	glBindRenderbuffer(GL_RENDERBUFFER, previousRenderbuffer);
	glBindBuffer(GL_PIXEL_UNPACK_BUFFER, previousUnpackBuffer);
	if(status != GL_FRAMEBUFFER_COMPLETE) {
		glDeleteFramebuffers(1, &framebuffer);
		glDeleteTextures(1, &texture);
		glDeleteRenderbuffers(1, &depth);
		throw std::runtime_error("Picking framebuffer is incomplete.");
	}
	this->cleanup();
	this->framebuffer_ = framebuffer;
	this->idTexture_ = texture;
	this->depthBuffer_ = depth;
	this->width_ = width;
	this->height_ = height;
}

std::uint32_t PickingBuffer::pick(const Scene& scene, const Shader& shader, int x, int y) const {
	if(!this->framebuffer_) {
		throw std::logic_error("Resize the picking buffer before picking.");
	}
	if(x < 0 || y < 0 || x >= this->width_ || y >= this->height_) {
		return 0;
	}
	const PickingState previousState;
	glBindFramebuffer(GL_FRAMEBUFFER, this->framebuffer_);
	glViewport(0, 0, this->width_, this->height_);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glDepthMask(GL_TRUE);
	glClearDepth(1.0);
	glColorMaski(0, GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_BLEND);
	glDisable(GL_SCISSOR_TEST);
	glDisable(GL_MULTISAMPLE);
	glDisable(GL_STENCIL_TEST);
	glDisable(GL_COLOR_LOGIC_OP);
	glDisable(GL_RASTERIZER_DISCARD);
	glDisable(GL_POLYGON_OFFSET_FILL);
	const GLuint background[4] = {0, 0, 0, 0};
	glClearBufferuiv(GL_COLOR, 0, background);
	glClear(GL_DEPTH_BUFFER_BIT);
	scene.renderPicking(shader);
	glBindBuffer(GL_PIXEL_PACK_BUFFER, 0);
	glPixelStorei(GL_PACK_ALIGNMENT, 4);
	glPixelStorei(GL_PACK_ROW_LENGTH, 0);
	glPixelStorei(GL_PACK_SKIP_PIXELS, 0);
	glPixelStorei(GL_PACK_SKIP_ROWS, 0);
	glPixelStorei(GL_PACK_SWAP_BYTES, GL_FALSE);
	std::uint32_t id = 0;
	glReadPixels(x, y, 1, 1, GL_RED_INTEGER, GL_UNSIGNED_INT, &id);
	return id;
}
