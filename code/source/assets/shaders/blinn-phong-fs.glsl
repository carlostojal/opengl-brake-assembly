#version 410 core

///
/// blinn-phong-fs.glsl
/// Carlos Tojal (c) 2026
///

in vec3 exPosition;
in vec3 exNormal;
in vec3 exLocalPosition;
in vec3 exLocalNormal;
in vec2 exTexcoord;
in vec4 exTangent;

layout(location = 0) out vec4 FragmentColor;

struct Material {
	vec3 baseColor;
	vec3 specularColor;
	float shininess;
	float ambientStrength;
	int normalMode;
};

struct DirectionalLight {
	vec3 direction;
	vec3 color;
	float intensity;
};

uniform Material material;
uniform DirectionalLight light;
uniform vec3 AmbientLightColor;
uniform mat3 NormalMatrix;
uniform sampler2D NormalMap;

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

// Mesh/normal-map values match graphics::NormalMode; the procedural mode belongs to BrakeDiskMaterial.
const int NORMAL_MAP = 1;
const int NORMAL_PROCEDURAL_DISK = 2;

// Procedural machining settings are supplied by BrakeDiskMaterial for each draw.
uniform float GrooveFrequency;
uniform float GrooveDepth;
uniform float NoiseScale;

const float TAU = 6.28318530718;

// one-dimensional gradient noise, as in mapping iii.
float gradient(float i) {
	return fract(sin(i * 127.1) * 43758.5453) < 0.5 ? -1.0 : 1.0;
}

float perlin(float x) {
	float i = floor(x);
	float t = fract(x);
	float a = gradient(i) * t;
	float b = gradient(i + 1.0) * (t - 1.0);
	return mix(a, b, smoothstep(0.0, 1.0, t));
}

float grooveHeight(float r) {
	// perturb the sinusoidal phase to vary the groove spacing.
	float phase = GrooveFrequency * r + 0.2 * perlin(r * NoiseScale);
	return -GrooveDepth * (0.5 + 0.5 * cos(TAU * phase));
}

vec3 normalFromMap(void) {
	vec3 normal = normalize(exNormal);
	// re-orthogonalize the tangent after interpolation.
	vec3 tangent = normalize(exTangent.xyz - normal * dot(normal, exTangent.xyz));
	// tangent.w preserves the handedness of the uv basis.
	vec3 bitangent = cross(normal, tangent) * exTangent.w;
	mat3 tangentToView = mat3(tangent, bitangent, normal);
	vec3 mappedNormal = texture(NormalMap, exTexcoord).xyz * 2.0 - 1.0;
	return normalize(tangentToView * normalize(mappedNormal));
}

vec3 normalFromDiskGrooves() {
	vec2 p = exLocalPosition.xy;
	float r = length(p);
	vec3 n = normalize(exLocalNormal);
	// central difference estimates the radial height derivative.
	float eps = 0.01 / GrooveFrequency;
	float dhdr = (grooveHeight(r + eps) - grooveHeight(r - eps)) / (2.0 * eps);
	vec3 heightGradient = vec3(dhdr * p / max(r, 0.000001), 0.0);
	return normalize(NormalMatrix * (n - heightGradient));
}

void main(void) {
	// Positions, normals and lighting vectors are evaluated in view coordinates.
	vec3 baseColor = material.baseColor;
	float shininess = material.shininess;
	vec3 normal = normalize(exNormal);
	if(material.normalMode == NORMAL_MAP) {
		normal = normalFromMap();
	} else if(material.normalMode == NORMAL_PROCEDURAL_DISK) {
		normal = normalFromDiskGrooves();
	}
	vec3 lightDirection = normalize(mat3(ViewMatrix) * -light.direction);
	vec3 viewDirection = vec3(0.0, 0.0, 1.0);
	// the perspective matrix has a zero bottom-right entry.
	if(ProjectionMatrix[3][3] == 0.0) {
		viewDirection = normalize(-exPosition);
	}

	float diffuseFactor = max(dot(normal, lightDirection), 0.0);
	float specularFactor = 0.0;
	vec3 halfVector = lightDirection + viewDirection;
	if(diffuseFactor > 0.0 && dot(halfVector, halfVector) > 0.000001) {
		specularFactor = pow(max(dot(normal, normalize(halfVector)), 0.0), shininess);
	}

	vec3 ambient = AmbientLightColor * baseColor * material.ambientStrength;
	vec3 diffuse = baseColor * diffuseFactor;
	vec3 specular = material.specularColor * specularFactor;
	vec3 color = ambient + light.color * light.intensity * (diffuse + specular);
	FragmentColor = vec4(color, 1.0);
}
