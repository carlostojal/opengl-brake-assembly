///
/// AssimpMeshLoader.cpp
/// Carlos Tojal (c) 2026
///

#include "AssimpMeshLoader.hpp"
#include "logging/Logger.hpp"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <stdexcept>

using namespace brake_assembly::graphics;

std::shared_ptr<Mesh> AssimpMeshLoader::load(const std::string& path) const {
	Assimp::Importer importer;
	const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate |
		aiProcess_JoinIdenticalVertices | aiProcess_GenSmoothNormals | aiProcess_CalcTangentSpace |
		aiProcess_ValidateDataStructure);
	if(!scene || !scene->mRootNode || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE)) {
		throw std::runtime_error("Failed to load mesh '" + path + "': " + importer.GetErrorString());
	}
	if(scene->mNumMeshes != 1) {
		throw std::runtime_error("Expected exactly one mesh in '" + path + "', found " +
			std::to_string(scene->mNumMeshes) + ".");
	}
	const aiMesh* mesh = scene->mMeshes[0];
	if(!mesh->HasPositions() || !mesh->HasFaces()) {
		throw std::runtime_error("Mesh '" + path + "' has no vertices or faces.");
	}

	std::vector<MeshVertex> vertices;
	vertices.reserve(mesh->mNumVertices);
	for(unsigned int i = 0; i < mesh->mNumVertices; ++i) {
		MeshVertex vertex{};
		const aiVector3D& position = mesh->mVertices[i];
		vertex.position = glm::vec3(position.x, position.y, position.z);
		vertex.normal = glm::vec3(0.0f);
		vertex.texcoord = glm::vec2(0.0f);
		if(mesh->HasNormals()) {
			const aiVector3D& normal = mesh->mNormals[i];
			vertex.normal = glm::vec3(normal.x, normal.y, normal.z);
		}
		if(mesh->HasTextureCoords(0)) {
			const aiVector3D& texcoord = mesh->mTextureCoords[0][i];
			vertex.texcoord = glm::vec2(texcoord.x, texcoord.y);
		}
		if(mesh->HasTangentsAndBitangents()) {
			const aiVector3D& tangent = mesh->mTangents[i];
			const aiVector3D& bitangent = mesh->mBitangents[i];
			const glm::vec3 direction(tangent.x, tangent.y, tangent.z);
			const glm::vec3 bitangentDirection(bitangent.x, bitangent.y, bitangent.z);
			const float handedness = glm::dot(glm::cross(vertex.normal, direction),
				bitangentDirection) < 0.0f ? -1.0f : 1.0f;
			vertex.tangent = glm::vec4(direction, handedness);
		}
		vertices.push_back(vertex);
	}

	std::vector<GLuint> indices;
	for(unsigned int i = 0; i < mesh->mNumFaces; ++i) {
		const aiFace& face = mesh->mFaces[i];
		if(face.mNumIndices != 3) {
			throw std::runtime_error("Mesh '" + path + "' contains a non-triangle face.");
		}
		for(unsigned int j = 0; j < face.mNumIndices; ++j) {
			indices.push_back(face.mIndices[j]);
		}
	}
	std::shared_ptr<Mesh> result = std::make_shared<Mesh>(vertices, indices);
	brake_assembly::logging::Logger::info("Loaded mesh '" + path + "' (" +
		std::to_string(vertices.size()) + " vertices, " + std::to_string(indices.size()) + " indices).");
	return result;
}
