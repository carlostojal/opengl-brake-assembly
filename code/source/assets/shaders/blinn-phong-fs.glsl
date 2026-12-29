#version 410 core

///
/// blinn-phong-fs.glsl
/// Carlos Tojal (c) 2026
///

in vec3 exViewDirection;
in vec3 exNormal;
in vec3 exLocalPosition;
in vec3 exLocalNormal;
in vec2 exTexcoord;
in vec3 exTangent;
in vec3 exBitangent;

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
uniform mat4 ModelMatrix;
uniform sampler2D NormalMap;

// Mesh/normal-map values match graphics::NormalMode; the procedural mode belongs to BrakeDiskMaterial.
const int NORMAL_MAP = 1;
const int NORMAL_PROCEDURAL_DISK = 2;

// Procedural machining settings are supplied by BrakeDiskMaterial for each draw.
uniform float GrooveFrequency;
uniform float GrooveDepth;
uniform float NoiseScale;

const float PI = 3.14159265359;

// one-dimensional gradient noise, as in mapping iii.
float gradient(float gridPosition) {
	return fract(sin(gridPosition * 127.1) * 43758.5453) < 0.5 ? -1.0 : 1.0;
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
	float phase = GrooveFrequency * r + 0.6 * perlin(r * NoiseScale);
	return -(GrooveDepth / 2.0) * (1.0 + cos(2.0 * PI * phase));
}

vec3 normalFromMap(void) {
	// normalize the interpolated normal so the projection below uses a unit vector.
	vec3 normal = normalize(exNormal);
	// the rasterizer interpolates vertex tangents and normals independently across each triangle.
	// even if each vertex pair is perpendicular, their interpolated vectors may not be.
	// normal * dot(normal, tangent) is the tangent component along the normal.
	// subtract that component to keep the tangent perpendicular to the normal, then normalize it to unit length.
	vec3 tangent = normalize(exTangent - normal * dot(normal, exTangent));
	// interpolation can also make the supplied bitangent lose perpendicularity.
	// remove its components along the normal and corrected tangent, then normalize.
	vec3 bitangent = normalize(exBitangent - normal * dot(normal, exBitangent)
		- tangent * dot(tangent, exBitangent));
	mat3 tangentToWorld = mat3(tangent, bitangent, normal);
	// sampled rgb values lie in [0, 1], while normal components need the range [-1, 1].
	// multiplying by 2 and subtracting 1 maps 0 to -1, 0.5 to 0, and 1 to 1.
	vec3 mappedNormal = texture(NormalMap, exTexcoord).xyz * 2.0 - 1.0;
	return normalize(tangentToWorld * normalize(mappedNormal));
}

vec3 normalFromDiskGrooves() {
	vec2 localPosition = exLocalPosition.xy;
	float radius = length(localPosition);
	vec3 originalNormal = normalize(exLocalNormal);
	// sample the profile a small radial step to either side to estimate its slope.
	float radialStep = 0.01 / GrooveFrequency;
	float radialSlope = (grooveHeight(radius + radialStep) - grooveHeight(radius - radialStep)) / (2.0 * radialStep);
	vec3 heightGradient = vec3(radialSlope * localPosition / max(radius, 0.000001), 0.0);
	return normalize(mat3(ModelMatrix) * (originalNormal - heightGradient));
}

void main(void) {
	// positions, normals and lighting vectors are evaluated in world coordinates.
	vec3 baseColor = material.baseColor;
	float shininess = material.shininess;
	vec3 normal = normalize(exNormal);
	if(material.normalMode == NORMAL_MAP) {
		normal = normalFromMap();
	} else if(material.normalMode == NORMAL_PROCEDURAL_DISK) {
		normal = normalFromDiskGrooves();
	}
	vec3 lightDirection = normalize(-light.direction);
	vec3 viewDirection = normalize(exViewDirection);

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
