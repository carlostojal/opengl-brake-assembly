///
/// Mesh.cpp
/// Carlos Tojal (c) 2026
///

#include "Mesh.hpp"
#include <GLFW/glfw3.h>

#include <cstddef>
#include <limits>
#include <stdexcept>

using namespace brake_assembly::graphics;

Mesh::Mesh(const std::vector<MeshVertex>& vertices, const std::vector<GLuint>& indices)
	: vao_(0), vbo_(0), ebo_(0), indexCount_(0) {
	if(vertices.empty() || indices.empty() || indices.size() % 3 != 0 ||
		indices.size() > static_cast<std::size_t>(std::numeric_limits<GLsizei>::max())) {
		throw std::invalid_argument("Mesh must contain a supported number of triangle indices.");
	}
	for(GLuint index : indices) {
		if(index >= vertices.size()) {
			throw std::invalid_argument("Mesh index is outside the vertex array.");
		}
	}
	if(!glfwGetCurrentContext() || !glGenVertexArrays) {
		throw std::logic_error("Mesh upload requires a current OpenGL context and initialized GLEW.");
	}

	GLint previousVao = 0;
	GLint previousBuffer = 0;
	glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previousVao);
	glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &previousBuffer);
	glGenVertexArrays(1, &this->vao_);
	glGenBuffers(1, &this->vbo_);
	glGenBuffers(1, &this->ebo_);
	glBindVertexArray(this->vao_);
	glBindBuffer(GL_ARRAY_BUFFER, this->vbo_);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(MeshVertex), vertices.data(), GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->ebo_);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
		reinterpret_cast<const void*>(offsetof(MeshVertex, position)));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
		reinterpret_cast<const void*>(offsetof(MeshVertex, normal)));
	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
		reinterpret_cast<const void*>(offsetof(MeshVertex, texcoord)));

	glEnableVertexAttribArray(4);
	glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(MeshVertex),
		reinterpret_cast<const void*>(offsetof(MeshVertex, tangent)));

	const GLenum error = glGetError();
	glBindVertexArray(previousVao);
	glBindBuffer(GL_ARRAY_BUFFER, previousBuffer);
	if(error != GL_NO_ERROR || !this->vao_ || !this->vbo_ || !this->ebo_) {
		this->cleanup();
		throw std::runtime_error("Failed to upload mesh buffers to OpenGL.");
	}
	this->indexCount_ = static_cast<GLsizei>(indices.size());
}

Mesh::~Mesh() {
	this->cleanup();
}

void Mesh::cleanup(void) noexcept {
	if(this->ebo_) {
		glDeleteBuffers(1, &this->ebo_);
		this->ebo_ = 0;
	}
	if(this->vbo_) {
		glDeleteBuffers(1, &this->vbo_);
		this->vbo_ = 0;
	}
	if(this->vao_) {
		glDeleteVertexArrays(1, &this->vao_);
		this->vao_ = 0;
	}
}

void Mesh::draw(void) const {
	GLint previousVao = 0;
	glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previousVao);
	glBindVertexArray(this->vao_);
	glDrawElements(GL_TRIANGLES, this->indexCount_, GL_UNSIGNED_INT, nullptr);
	glBindVertexArray(previousVao);
}

GLsizei Mesh::getIndexCount(void) const {
	return this->indexCount_;
}
