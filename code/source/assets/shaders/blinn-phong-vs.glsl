#version 410 core

///
/// blinn-phong-vs.glsl
/// Carlos Tojal (c) 2026
///

layout(location = 1) in vec3 inPosition;
layout(location = 2) in vec3 inNormal;
layout(location = 3) in vec2 inTexcoord;
layout(location = 4) in vec3 inTangent;
layout(location = 5) in vec3 inBitangent;

uniform mat4 ModelMatrix;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

out vec3 exViewDirection;
out vec3 exNormal;
out vec3 exLocalPosition;
out vec3 exLocalNormal;
out vec2 exTexcoord;
out vec3 exTangent;
out vec3 exBitangent;

void main(void) {
	vec4 worldPosition = ModelMatrix * vec4(inPosition, 1.0);
	// scene objects only translate and rotate, so the model rotation also transforms normals.
	exNormal = mat3(ModelMatrix) * inNormal;
	exLocalPosition = inPosition;
	exLocalNormal = inNormal;
	exTexcoord = inTexcoord;
	exTangent = mat3(ModelMatrix) * inTangent;
	exBitangent = mat3(ModelMatrix) * inBitangent;
	mat4 cameraToWorld = inverse(ViewMatrix);
	// the fourth column of the inverse view matrix gives the camera position in world space.
	vec3 cameraPosition = cameraToWorld[3].xyz;
	// the camera looks along local -z, so negate the third column to get its world forward direction.
	vec3 cameraForward = -cameraToWorld[2].xyz;
	// orthographic rays are parallel; perspective rays point from each vertex to the camera.
	exViewDirection = -cameraForward;
	if(ProjectionMatrix[3][3] == 0.0) {
		exViewDirection = cameraPosition - worldPosition.xyz;
	}
	gl_Position = ProjectionMatrix * ViewMatrix * worldPosition;
}
