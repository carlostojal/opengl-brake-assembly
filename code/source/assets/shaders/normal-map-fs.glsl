#version 410 core

///
/// normal-map-fs.glsl
/// Carlos Tojal (c) 2026
///

in vec3 exPosition;
in vec3 exNormal;
in vec2 exTexcoord;
in vec4 exTangent;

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

uniform sampler2D NormalMap;
uniform float NormalMapStrength = 1.0;

uniform Material material;
uniform DirectionalLight light;
uniform vec3 AmbientLightColor;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

void main(void) {
	// Positions, normals and lighting vectors are evaluated in view coordinates.
	vec3 normal = normalize(exNormal);
	// Re-orthogonalize the interpolated tangent and account for mirrored UV islands.
	vec3 tangent = normalize(exTangent.xyz - normal * dot(normal, exTangent.xyz));
	vec3 bitangent = cross(normal, tangent) * exTangent.w;
	mat3 tangentToView = mat3(tangent, bitangent, normal);
	vec3 mappedNormal = texture(NormalMap, exTexcoord).xyz * 2.0 - 1.0;
	mappedNormal.xy *= NormalMapStrength;
	normal = normalize(tangentToView * normalize(mappedNormal));
	vec3 lightDirection = normalize(mat3(ViewMatrix) * -light.direction);
	vec3 viewDirection = vec3(0.0, 0.0, 1.0);
	if(ProjectionMatrix[3][3] == 0.0) {
		viewDirection = normalize(-exPosition);
	}

	float diffuseFactor = max(dot(normal, lightDirection), 0.0);
	float specularFactor = 0.0;
	vec3 halfVector = lightDirection + viewDirection;
	if(diffuseFactor > 0.0 && dot(halfVector, halfVector) > 0.000001) {
		specularFactor = pow(max(dot(normal, normalize(halfVector)), 0.0), material.shininess);
	}

	vec3 ambient = AmbientLightColor * material.baseColor * material.ambientStrength;
	vec3 diffuse = material.baseColor * diffuseFactor;
	vec3 specular = material.specularColor * specularFactor;
	vec3 color = ambient + light.color * light.intensity * (diffuse + specular);
	FragmentColor = vec4(color, 1.0);
}
