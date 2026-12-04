#version 410 core

///
/// blinn-phong-vs.glsl
/// Carlos Tojal (c) 2026
///

layout(location = 1) in vec3 inPosition;
layout(location = 2) in vec3 inNormal;

uniform mat4 ModelMatrix;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

out vec3 exPosition;
out vec3 exNormal;
out vec3 exLocalPosition;
out vec3 exLocalNormal;

void main(void) {
	mat4 modelView = ViewMatrix * ModelMatrix;
	vec4 viewPosition = modelView * vec4(inPosition, 1.0);
	exPosition = viewPosition.xyz;
	exNormal = transpose(inverse(mat3(modelView))) * inNormal;
	exLocalPosition = inPosition;
	exLocalNormal = inNormal;
	gl_Position = ProjectionMatrix * viewPosition;
}
