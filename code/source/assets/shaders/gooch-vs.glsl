#version 410 core

///
/// gooch-vs.glsl
/// Carlos Tojal (c) 2026
///

layout(location = 1) in vec3 inPosition;
layout(location = 2) in vec3 inNormal;

uniform mat4 ModelMatrix;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

out vec3 exViewDirection;
out vec3 exNormal;

void main(void) {
	vec4 worldPosition = ModelMatrix * vec4(inPosition, 1.0);
	// scene objects only translate and rotate, so the model rotation also transforms normals.
	exNormal = mat3(ModelMatrix) * inNormal;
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
