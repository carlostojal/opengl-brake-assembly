#version 410 core

layout(location = 1) in vec3 inPosition;
layout(location = 2) in vec3 inNormal;

uniform mat4 ModelMatrix;
uniform float OutlineWidth;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

void main(void) {
	vec3 worldPosition = vec3(ModelMatrix * vec4(inPosition, 1.0));
	// scene transforms only translate and rotate, so the model rotation also transforms normals.
	vec3 worldNormal = normalize(mat3(ModelMatrix) * inNormal);
	// expand in world units; only the back faces of this shell are drawn.
	worldPosition += worldNormal * OutlineWidth;
	gl_Position = ProjectionMatrix * ViewMatrix * vec4(worldPosition, 1.0);
}
