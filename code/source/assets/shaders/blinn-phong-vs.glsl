#version 410 core

///
/// blinn-phong-vs.glsl
/// Carlos Tojal (c) 2026
///

layout(location = 1) in vec3 inPosition;
layout(location = 2) in vec3 inNormal;
layout(location = 3) in vec2 inTexcoord;
layout(location = 4) in vec4 inTangent;

uniform mat4 ModelMatrix;
uniform mat3 NormalMatrix;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

out vec3 exPosition;
out vec3 exNormal;
out vec3 exLocalPosition;
out vec3 exLocalNormal;
out vec2 exTexcoord;
out vec4 exTangent;

void main(void) {
	mat4 modelView = ViewMatrix * ModelMatrix;
	vec4 viewPosition = modelView * vec4(inPosition, 1.0);
	exPosition = viewPosition.xyz;
	exNormal = NormalMatrix * inNormal;
	exLocalPosition = inPosition;
	exLocalNormal = inNormal;
	exTexcoord = inTexcoord;
	exTangent = vec4(mat3(modelView) * inTangent.xyz, inTangent.w);
	gl_Position = ProjectionMatrix * viewPosition;
}
