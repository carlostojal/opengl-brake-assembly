#version 410 core

///
/// gooch-fs.glsl
/// Carlos Tojal (c) 2026
///

in vec3 exPosition;
in vec3 exNormal;

layout(location = 0) out vec4 FragmentColor;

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
uniform vec3 AmbientLightColor;

uniform vec3 CoolColor = vec3(0.0, 0.0, 0.45);
uniform vec3 WarmColor = vec3(0.45, 0.40, 0.0);
uniform float CoolMix = 0.25;
uniform float WarmMix = 0.50;
uniform float SpecularStrength = 0.25;
uniform float SilhouetteThreshold = 0.35;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

void main(void) {
	vec3 normal = normalize(exNormal);
	vec3 lightDirection = normalize(mat3(ViewMatrix) * -light.direction);
	float facingLight = dot(normal, lightDirection);
	float tone = clamp(0.5 * (facingLight + 1.0), 0.0, 1.0);
	vec3 cool = CoolColor + CoolMix * material.baseColor;
	vec3 warm = WarmColor + WarmMix * material.baseColor;
	vec3 surface = mix(cool, warm, tone);

	vec3 viewDirection = vec3(0.0, 0.0, 1.0);
	// the perspective matrix has a zero bottom-right entry.
	if(ProjectionMatrix[3][3] == 0.0) {
		viewDirection = normalize(-exPosition);
	}
	vec3 halfVector = lightDirection + viewDirection;
	float highlight = 0.0;
	if(facingLight > 0.0 && dot(halfVector, halfVector) > 0.000001) {
		highlight = pow(max(dot(normal, normalize(halfVector)), 0.0), material.shininess);
	}
	vec3 ambient = AmbientLightColor * material.baseColor * material.ambientStrength;
	vec3 color = ambient + light.color * light.intensity *
		(surface + SpecularStrength * material.specularColor * highlight);
	if(abs(dot(normal, viewDirection)) < SilhouetteThreshold) {
		color = vec3(0.0);
	}
	FragmentColor = vec4(color, 1.0);
}
