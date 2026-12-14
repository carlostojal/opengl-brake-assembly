#version 410 core

///
/// mesh-fs.glsl
/// Carlos Tojal (c) 2026
///

layout(location = 0) out vec4 FragmentColor;

struct Material {
	vec3 baseColor;
	vec3 specularColor;
	float shininess;
	float ambientStrength;
};

uniform Material material;

void main(void) {
	FragmentColor = vec4(material.baseColor, 1.0);
}
