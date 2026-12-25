///
/// Shader.cpp
/// Carlos Tojal (c) 2026
///

#include "Shader.hpp"
#include "logging/Logger.hpp"

#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <iterator>
#include <stdexcept>

using namespace brake_assembly::graphics;

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
	: program_(0) {

	GLuint vertex = 0;
	GLuint fragment = 0;
	try {
		vertex = Shader::compileShader(GL_VERTEX_SHADER, vertexPath);
		fragment = Shader::compileShader(GL_FRAGMENT_SHADER, fragmentPath);
		this->program_ = glCreateProgram();
		if(!this->program_) {
			throw std::runtime_error("Failed to create shader program.");
		}
		glAttachShader(this->program_, vertex);
		glAttachShader(this->program_, fragment);
		glLinkProgram(this->program_);
		GLint linked = GL_FALSE;
		glGetProgramiv(this->program_, GL_LINK_STATUS, &linked);
		if(linked != GL_TRUE) {
			GLint length = 0;
			glGetProgramiv(this->program_, GL_INFO_LOG_LENGTH, &length);
			std::string log(length > 0 ? length : 1, '\0');
			GLsizei written = 0;
			glGetProgramInfoLog(this->program_, static_cast<GLsizei>(log.size()), &written, log.data());
			log.resize(written);
			throw std::runtime_error("Failed to link shaders '" + vertexPath + "' and '" +
				fragmentPath + "': " + log);
		}
		glDetachShader(this->program_, vertex);
		glDetachShader(this->program_, fragment);
		brake_assembly::logging::Logger::info("Linked shader program: '" + vertexPath +
			"', '" + fragmentPath + "'.");
	} catch(...) {
		if(this->program_) {
			glDeleteProgram(this->program_);
			this->program_ = 0;
		}
		if(vertex) {
			glDeleteShader(vertex);
		}
		if(fragment) {
			glDeleteShader(fragment);
		}
		throw;
	}
	glDeleteShader(vertex);
	glDeleteShader(fragment);
}

Shader::~Shader() {
	if(this->program_) {
		glDeleteProgram(this->program_);
	}
}

std::string Shader::readSource(const std::string& path) {
	std::ifstream file(path, std::ios::binary);
	if(!file) {
		throw std::runtime_error("Failed to open shader file '" + path + "'.");
	}
	std::string source((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
	if(file.bad()) {
		throw std::runtime_error("Failed to read shader file '" + path + "'.");
	}
	return source;
}

GLuint Shader::compileShader(GLenum type, const std::string& path) {
	const std::string source = Shader::readSource(path);
	const char* code = source.c_str();
	const GLuint shader = glCreateShader(type);
	if(!shader) {
		throw std::runtime_error("Failed to create shader for '" + path + "'.");
	}
	try {
		glShaderSource(shader, 1, &code, nullptr);
		glCompileShader(shader);
		GLint compiled = GL_FALSE;
		glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
		if(compiled != GL_TRUE) {
			GLint length = 0;
			glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
			std::string log(length > 0 ? length : 1, '\0');
			GLsizei written = 0;
			glGetShaderInfoLog(shader, static_cast<GLsizei>(log.size()), &written, log.data());
			log.resize(written);
			throw std::runtime_error("Failed to compile shader '" + path + "': " + log);
		}
	} catch(...) {
		glDeleteShader(shader);
		throw;
	}
	return shader;
}

void Shader::bind(void) const {
	glUseProgram(this->program_);
}

void Shader::unbind(void) {
	glUseProgram(0);
}

void Shader::setMat4(const std::string& name, const glm::mat4& matrix) const {
	const GLint location = this->uniformLocation(name);
	glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

GLint Shader::uniformLocation(const std::string& name) const {
	const std::unordered_map<std::string, GLint>::const_iterator found = this->uniformLocations_.find(name);
	if(found != this->uniformLocations_.end()) {
		return found->second;
	}
	const GLint location = glGetUniformLocation(this->program_, name.c_str());
	this->uniformLocations_.emplace(name, location);
	return location;
}

void Shader::setMat3(const std::string& name, const glm::mat3& matrix) const {
	const GLint location = this->uniformLocation(name);
	glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::setFloat(const std::string& name, float value) const {
	const GLint location = this->uniformLocation(name);
	glUniform1f(location, value);
}

void Shader::setMaterial(const Material& material) const {
	// opengl ignores location -1 for uniforms unused by this shader.
	glUniform3fv(this->uniformLocation("material.baseColor"),
		1, glm::value_ptr(material.getBaseColor()));
	glUniform3fv(this->uniformLocation("material.specularColor"),
		1, glm::value_ptr(material.getSpecularColor()));
	glUniform1f(this->uniformLocation("material.shininess"), material.getShininess());
	glUniform1f(this->uniformLocation("material.ambientStrength"), material.getAmbientStrength());
	glUniform1i(this->uniformLocation("material.normalMode"), static_cast<int>(material.getNormalMode()));
	material.configureShader(*this);
}

void Shader::setLight(const Light& light) const {
	glUniform3fv(this->uniformLocation("light.direction"),
		1, glm::value_ptr(light.getDirection()));
	glUniform3fv(this->uniformLocation("light.color"),
		1, glm::value_ptr(light.getColor()));
	glUniform1f(this->uniformLocation("light.intensity"), light.getIntensity());
}

void Shader::setAmbientLightColor(const glm::vec3& color) const {
	glUniform3fv(this->uniformLocation("AmbientLightColor"), 1, glm::value_ptr(color));
}

void Shader::bindUniformBlock(const std::string& name, GLuint binding) const {
	const GLuint index = glGetUniformBlockIndex(this->program_, name.c_str());
	if(index == GL_INVALID_INDEX) {
		throw std::invalid_argument("Uniform block '" + name + "' is missing or inactive.");
	}
	glUniformBlockBinding(this->program_, index, binding);
}

void Shader::setInt(const std::string& name, int value) const {
	glUniform1i(this->uniformLocation(name), value);
}

bool Shader::hasUniform(const std::string& name) const {
	return this->uniformLocation(name) >= 0;
}
