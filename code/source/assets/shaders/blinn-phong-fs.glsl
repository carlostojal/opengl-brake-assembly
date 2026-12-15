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
	float normalMapStrength;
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

layout(std140) uniform Camera {
	mat4 ViewMatrix;
	mat4 ProjectionMatrix;
};

// These values match graphics::NormalMode. All objects share this shader program.
const int NORMAL_MESH = 0;
const int NORMAL_MAP = 1;
const int NORMAL_PROCEDURAL_DISK = 2;

// Tunable independently, without textures or changes to the mesh.
// Turned grey cast iron reference: Dizdar et al. (2020), Table 1, GCI sample.
// https://doi.org/10.3390/atmos11060621 (RSm = 210 um, Ra = 1.76 um).
// Approximate nominal spacing and roughness, not a reconstruction of the measured surface.
// For sharpness = 1 without noise or filtering, peak-to-valley depth D gives Ra = D / PI.
uniform float GrooveFrequency = 4800.0; // cycles/metre, about 0.208 mm apart
uniform float GrooveDepth = 0.0000055; // 5.5 micrometres peak-to-valley; nominal Ra about 1.75 um
// Noise parameters below are visual tuning, not measured statistics from the paper.
uniform float SpacingVariation = 0.20; // phase displacement in cycles
uniform float SpacingNoiseScale = 1600.0; // noise lattice spacing about 0.625 mm
uniform float DepthVariation = 0.35; // fractional depth variation, [0, 1]
uniform float DepthNoiseScale = 2400.0; // noise lattice spacing about 0.417 mm
uniform float AngularVariation = 0.12; // fractional variation over each face, [0, 1]
uniform float WearNoiseScale = 95.0;
uniform float GrooveSharpness = 1.0; // 1 gives a rounded sinusoid; larger values narrow the grooves
uniform float ContactInnerRadius = 0.085;
uniform float ContactOuterRadius = 0.148;
uniform float ContactEdgeWidth = 0.002;
uniform float NoiseSeed = 17.0;

const float TAU = 6.28318530718;

float hash(vec2 p) {
	vec3 q = fract(vec3(p.xyx) * 0.1031);
	q += dot(q, q.yzx + 33.33);
	return fract((q.x + q.y) * q.z);
}

// Smooth value noise in [-1, 1], followed by its analytic derivative.
vec2 valueNoise1D(float x) {
	float cell = floor(x);
	float t = fract(x);
	float a = hash(vec2(cell, NoiseSeed));
	float b = hash(vec2(cell + 1.0, NoiseSeed));
	float u = t * t * (3.0 - 2.0 * t);
	return vec2(2.0 * mix(a, b, u) - 1.0,
		12.0 * (b - a) * t * (1.0 - t));
}

// Value, derivative in X, derivative in Y. Cartesian sampling avoids an angular seam.
vec3 valueNoise2D(vec2 p) {
	vec2 cell = floor(p);
	vec2 t = fract(p);
	vec2 u = t * t * (3.0 - 2.0 * t);
	vec2 du = 6.0 * t * (1.0 - t);
	vec2 seed = vec2(NoiseSeed, NoiseSeed * 0.73);
	float a = hash(cell + seed);
	float b = hash(cell + vec2(1.0, 0.0) + seed);
	float c = hash(cell + vec2(0.0, 1.0) + seed);
	float d = hash(cell + vec2(1.0) + seed);
	return vec3(2.0 * mix(mix(a, b, u.x), mix(c, d, u.x), u.y) - 1.0,
		2.0 * mix(b - a, d - c, u.y) * du.x,
		2.0 * mix(c - a, d - b, u.x) * du.y);
}

vec3 normalFromMap(void) {
	vec3 normal = normalize(exNormal);
	// Re-orthogonalize the interpolated tangent and account for mirrored UV islands.
	vec3 tangent = normalize(exTangent.xyz - normal * dot(normal, exTangent.xyz));
	vec3 bitangent = cross(normal, tangent) * exTangent.w;
	mat3 tangentToView = mat3(tangent, bitangent, normal);
	vec3 mappedNormal = texture(NormalMap, exTexcoord).xyz * 2.0 - 1.0;
	mappedNormal.xy *= material.normalMapStrength;
	return normalize(tangentToView * normalize(mappedNormal));
}

vec3 normalFromDiskGrooves(inout vec3 baseColor, inout float shininess) {
	vec2 p = exLocalPosition.xy;
	float r = length(p);
	vec2 radial = p / max(r, 0.000001);
	vec3 localNormal = normalize(exLocalNormal);
	float edge = max(ContactEdgeWidth, 0.000001);
	float mask = smoothstep(ContactInnerRadius, ContactInnerRadius + edge, r)
		* (1.0 - smoothstep(ContactOuterRadius - edge, ContactOuterRadius, r))
		* smoothstep(0.95, 0.995, abs(localNormal.z));

	float frequency = max(GrooveFrequency, 0.0);
	float spacingScale = max(SpacingNoiseScale, 0.000001);
	// |valueNoise1D'| <= 3. Keep the phase increasing even with strong spacing noise.
	float warp = clamp(SpacingVariation, 0.0, 0.8 * frequency / (3.0 * spacingScale));
	vec2 spacing = valueNoise1D(r * spacingScale);
	float phase = frequency * r + warp * spacing.x;
	vec2 phaseGradient = (frequency + warp * spacing.y * spacingScale) * radial;

	vec2 depthNoise = valueNoise1D(r * DepthNoiseScale + 31.7);
	float depthVariation = clamp(DepthVariation, 0.0, 1.0);
	float amplitude = 1.0 + depthVariation * depthNoise.x;
	vec2 amplitudeGradient = depthVariation * depthNoise.y * DepthNoiseScale * radial;
	vec3 wear = valueNoise2D(p * WearNoiseScale);
	float angularVariation = clamp(AngularVariation, 0.0, 1.0);
	float modulation = 1.0 + angularVariation * wear.x;
	vec2 modulationGradient = angularVariation * wear.yz * WearNoiseScale;

	float wave = 0.5 + 0.5 * cos(TAU * phase);
	float sharpness = max(GrooveSharpness, 1.0);
	float profile = pow(wave, sharpness);
	vec2 profileGradient = -0.5 * TAU * sharpness
		* pow(max(wave, 0.000001), sharpness - 1.0) * sin(TAU * phase) * phaseGradient;
	// Height is -depth * amplitude * modulation * profile. Differentiate before filtering.
	vec2 heightGradient = -max(GrooveDepth, 0.0) * (
		amplitude * modulation * profileGradient
		+ profile * (modulation * amplitudeGradient + amplitude * modulationGradient));

	// Remove unresolved rings before they alias. Narrow profiles contain higher harmonics.
	float footprint = fwidth(phase) * max(1.0, sharpness);
	float resolved = 1.0 - smoothstep(0.15, 0.75, footprint);
	vec3 gradient = vec3(heightGradient, 0.0);
	gradient -= localNormal * dot(localNormal, gradient);
	vec3 bumpedLocalNormal = normalize(localNormal - mask * resolved * gradient);
	mat3 normalMatrix = transpose(inverse(mat3(ViewMatrix * ModelMatrix)));
	// Unresolved machining marks contribute a broader highlight rather than flickering rings.
	shininess = mix(shininess, shininess * 0.65, mask * (1.0 - resolved));
	baseColor *= 1.0 - 0.035 * mask * resolved * profile;
	return normalize(normalMatrix * bumpedLocalNormal);

}

void main(void) {
	// Positions, normals and lighting vectors are evaluated in view coordinates.
	vec3 baseColor = material.baseColor;
	float shininess = material.shininess;
	vec3 normal = normalize(exNormal);
	if(material.normalMode == NORMAL_MAP) {
		normal = normalFromMap();
	} else if(material.normalMode == NORMAL_PROCEDURAL_DISK) {
		normal = normalFromDiskGrooves(baseColor, shininess);
	}
	vec3 lightDirection = normalize(mat3(ViewMatrix) * -light.direction);
	vec3 viewDirection = vec3(0.0, 0.0, 1.0);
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
