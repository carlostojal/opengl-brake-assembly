#version 410 core

///
/// gooch-fs.glsl
/// Carlos Tojal (c) 2026
///

in vec3 exViewDirection;
in vec3 exNormal;
in vec3 exSurface;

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

uniform float SpecularStrength = 0.25;
uniform float SilhouetteThreshold = 0.35;

void main(void) {
	vec3 normal = normalize(exNormal);
	vec3 lightDirection = normalize(-light.direction);
	float facingLight = dot(normal, lightDirection);

	// evaluate the specular highlight per fragment using the interpolated normal and viewing direction.
	vec3 viewDirection = normalize(exViewDirection);
	vec3 halfVector = lightDirection + viewDirection;
	float highlight = 0.0;
	if(facingLight > 0.0 && dot(halfVector, halfVector) > 0.000001) {
		highlight = pow(max(dot(normal, normalize(halfVector)), 0.0), material.shininess);
	}
	vec3 ambient = AmbientLightColor * material.baseColor * material.ambientStrength;
	vec3 color = ambient + light.color * light.intensity *
		(exSurface + SpecularStrength * material.specularColor * highlight);
	if(abs(dot(normal, viewDirection)) < SilhouetteThreshold) {
		color = vec3(0.0);
	}
	FragmentColor = vec4(color, 1.0);
}
