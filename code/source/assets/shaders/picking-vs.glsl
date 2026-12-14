#version 410 core

///
/// picking-vs.glsl
/// Carlos Tojal (c) 2026
///

layout(location = 1) in vec3 inPosition;

uniform mat4 ModelMatrix;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

void main(void) {
	gl_Position = ProjectionMatrix * ViewMatrix * ModelMatrix * vec4(inPosition, 1.0);
}
