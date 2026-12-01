#version 410 core

///
/// picking-fs.glsl
/// Carlos Tojal (c) 2026
///

layout(location = 0) out uint ObjectID;

uniform uint objectID;

void main(void) {
	ObjectID = objectID;
}
