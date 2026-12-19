#version 410 core

///
/// gooch-vs.glsl
/// Carlos Tojal (c) 2026
///

layout(location = 1) in vec3 inPosition;
layout(location = 2) in vec3 inNormal;

uniform mat4 ModelMatrix;
uniform mat3 NormalMatrix;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

out vec3 exPosition;
out vec3 exNormal;

void main(void) {
	mat4 modelView = ViewMatrix * ModelMatrix;
	vec4 viewPosition = modelView * vec4(inPosition, 1.0);
	exPosition = viewPosition.xyz;
	exNormal = NormalMatrix * inNormal;
	gl_Position = ProjectionMatrix * viewPosition;
}
