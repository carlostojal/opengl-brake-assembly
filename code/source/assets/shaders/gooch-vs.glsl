#version 410 core

///
/// gooch-vs.glsl
/// Carlos Tojal (c) 2026
///

layout(location = 1) in vec3 inPosition;
layout(location = 2) in vec3 inNormal;

uniform mat4 ModelMatrix;

struct Material {
	vec3 baseColor;
	vec3 specularColor;
	float shininess;
	float ambientStrength;
};

struct DirectionalLight {
	vec3 direction;
	vec3 color;
	float intensity;
};

uniform Material material;
uniform DirectionalLight light;
uniform vec3 CoolColor = vec3(0.0, 0.0, 0.45);
uniform vec3 WarmColor = vec3(0.40, 0.40, 0.15);
uniform float CoolMix = 0.25;
uniform float WarmMix = 0.50;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

out vec3 exViewDirection;
out vec3 exNormal;
out vec3 exSurface;

void main(void) {
	vec4 worldPosition = ModelMatrix * vec4(inPosition, 1.0);
	// scene objects only translate and rotate, so the model rotation also transforms normals.
	exNormal = mat3(ModelMatrix) * inNormal;
	// compute the cool-to-warm diffuse color per vertex; the rasterizer interpolates it across each triangle.
	vec3 normal = normalize(exNormal);
	vec3 lightDirection = normalize(-light.direction);
	float facingLight = dot(normal, lightDirection);
	float tone = clamp(0.5 * (facingLight + 1.0), 0.0, 1.0);
	vec3 cool = CoolColor + CoolMix * material.baseColor;
	vec3 warm = WarmColor + WarmMix * material.baseColor;
	exSurface = mix(cool, warm, tone);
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
