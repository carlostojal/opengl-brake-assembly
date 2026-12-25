///
/// Sampler.cpp
/// Carlos Tojal (c) 2026
///

#include "Sampler.hpp"

#include <stdexcept>

using namespace brake_assembly::graphics;

Sampler::Sampler(GLenum minFilter, GLenum magFilter, GLenum wrapS, GLenum wrapT) : id_(0) {
	glGenSamplers(1, &this->id_);
	glSamplerParameteri(this->id_, GL_TEXTURE_MIN_FILTER, minFilter);
	glSamplerParameteri(this->id_, GL_TEXTURE_MAG_FILTER, magFilter);
	glSamplerParameteri(this->id_, GL_TEXTURE_WRAP_S, wrapS);
	glSamplerParameteri(this->id_, GL_TEXTURE_WRAP_T, wrapT);
	if(glGetError() != GL_NO_ERROR || !this->id_) {
		glDeleteSamplers(1, &this->id_);
		throw std::runtime_error("Failed to create texture sampler.");
	}
}

Sampler::~Sampler() {
	glDeleteSamplers(1, &this->id_);
}

GLuint Sampler::getID(void) const {
	return this->id_;
}
