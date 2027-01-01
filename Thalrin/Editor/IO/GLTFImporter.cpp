#include "GLTFImporter.h"

#define TINYGLTF_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
// #define TINYGLTF_NOEXCEPTION // optional. disable exception handling.
#include <tiny_gltf.h>
#include <Thalrin/Debug.h>

using namespace Thalrin::Graphics;

enum class DataType
{
	BYTE = 5120,
	UNSIGNED_BYTE = 5121,
	SHORT = 5122,
	UNSIGNED_SHORT = 5123,
	INT = 5124,
	UNSIGNED_INT = 5125,
	FLOAT = 5126
};

enum class RenderModes
{
	POINTS = 0,
	LINES = 1,
	LINE_LOOP = 2,
	LINE_STRIP = 3,
	TRIANGLES = 4,
	TRIANGLE_STRIP = 5,
	TRIANGLE_FAN = 6
};

std::string GetDataTypeString(DataType componentType)
{
	switch (componentType)
	{
	case DataType::BYTE:
		return "BYTE";
	case DataType::UNSIGNED_BYTE:
		return "UNSIGNED BYTE";
	case DataType::SHORT:
		return "SHORT";
	case DataType::UNSIGNED_SHORT:
		return "UNSIGNED SHORT";
	case DataType::INT:
		return "INT";
	case DataType::UNSIGNED_INT:
		return "UNSIGNED INT";
	case DataType::FLOAT:
		return "FLOAT";
	default:
		return "UNKNOWN";
	}
}

void GLTFImporter::ParseGLTFFileFormat(Mesh* mesh)
{
	tinygltf::Model model;
	tinygltf::TinyGLTF loader;
	std::string err;
	std::string warn;
	std::string filename = "./Assets/3D Models/Monkey.glb";

	//bool ret = loader.LoadASCIIFromFile(&model, &err, &warn, filename);
	bool ret = loader.LoadBinaryFromFile(&model, &err, &warn, filename); // for binary glTF(.glb)

	if (!warn.empty()) {
		printf("Warn: %s\n", warn.c_str());
	}

	if (!err.empty()) {
		printf("Err: %s\n", err.c_str());
	}

	if (!ret) {
		printf("Failed to parse glTF: %s\n", filename.c_str());
	}

	int positionIndexInAccessors = model.meshes[0].primitives[0].attributes.at("POSITION");
	int normalIndexInAccessors = model.meshes[0].primitives[0].attributes.at("NORMAL");
	int texCoordIndexInAccessors = model.meshes[0].primitives[0].attributes.at("TEXCOORD_0");
	int indicesIndexInAccessors = model.meshes[0].primitives[0].indices;

	int positionInBufferViewIndex = model.accessors[positionIndexInAccessors].bufferView;
	int normalInBufferViewIndex = model.accessors[normalIndexInAccessors].bufferView;
	int texCoordInBufferViewIndex = model.accessors[texCoordIndexInAccessors].bufferView;
	int indicesInBufferViewIndex = model.accessors[indicesIndexInAccessors].bufferView;

	int vertexBufferSize = -1;
	int indexBufferSize = model.accessors[indicesIndexInAccessors].count;

	if (model.accessors[positionIndexInAccessors].count == model.accessors[normalIndexInAccessors].count &&
		model.accessors[positionIndexInAccessors].count == model.accessors[texCoordIndexInAccessors].count)
	{
		vertexBufferSize = model.accessors[positionIndexInAccessors].count;
	}
	else
	{
		Debug::LogFatal("Vertex buffer count for position, normal, and UV does not match");
	}

	if (model.meshes[0].primitives[0].mode != (int)RenderModes::TRIANGLES)
	{
		Debug::LogFatal("Rendering Modes for the mesh has to be a triangle");
	}

	DataType positionDataType = (DataType)model.accessors[positionIndexInAccessors].componentType;
	DataType normalDataType = (DataType)model.accessors[normalIndexInAccessors].componentType;
	DataType texCoordDataType = (DataType)model.accessors[texCoordIndexInAccessors].componentType;
	DataType indicesDataType = (DataType)model.accessors[indicesIndexInAccessors].componentType;

	int vectorComponentCountInPosition = tinygltf::GetNumComponentsInType(model.accessors[positionIndexInAccessors].type);
	int vectorComponentCountInNormal = tinygltf::GetNumComponentsInType(model.accessors[normalIndexInAccessors].type);
	int vectorComponentCountInUV = tinygltf::GetNumComponentsInType(model.accessors[texCoordIndexInAccessors].type);
	int vectorComponentCountInIndices = tinygltf::GetNumComponentsInType(model.accessors[indicesIndexInAccessors].type);

	if (vectorComponentCountInPosition != 3 ||
		vectorComponentCountInNormal != 3 ||
		vectorComponentCountInUV != 2)
	{
		Debug::LogFatal("Position has to be a vec3, Normal has to be a vec3, and UV has to be a vec2");
	}

	if (positionDataType != DataType::FLOAT ||
		normalDataType != DataType::FLOAT ||
		texCoordDataType != DataType::FLOAT)
	{
		Debug::LogFatal(
			("Position is " + GetDataTypeString(positionDataType) + ", " +
			"Normal is " + GetDataTypeString(normalDataType) + ", " +
			"and UV is " + GetDataTypeString(texCoordDataType) + ". " +
			"All three types will be converted to float.").c_str());
	}

	mesh->vertices = std::vector<PNTCVertex>(vertexBufferSize);

	int currentVertexIndex = 0;
	int offset = model.bufferViews[positionInBufferViewIndex].byteOffset;
	while (currentVertexIndex < vertexBufferSize)
	{
		float x = *(const float*)(&model.buffers[0].data[offset + 0]);
		float y = *(const float*)(&model.buffers[0].data[offset + 4]);
		float z = *(const float*)(&model.buffers[0].data[offset + 8]);
		mesh->vertices[currentVertexIndex].position = Vector3f(x, y, z);
		currentVertexIndex++;
		offset += sizeof(float) * 3;
	}

	currentVertexIndex = 0;
	offset = model.bufferViews[normalInBufferViewIndex].byteOffset;
	while (currentVertexIndex < vertexBufferSize)
	{
		float x = *(const float*)(&model.buffers[0].data[offset + 0]);
		float y = *(const float*)(&model.buffers[0].data[offset + 4]);
		float z = *(const float*)(&model.buffers[0].data[offset + 8]);
		mesh->vertices[currentVertexIndex].normal = Vector3f(x, y, z);
		currentVertexIndex++;
		offset += sizeof(float) * 3;
	}

	currentVertexIndex = 0;
	offset = model.bufferViews[texCoordInBufferViewIndex].byteOffset;
	while (currentVertexIndex < vertexBufferSize)
	{
		float x = *(const float*)(&model.buffers[0].data[offset + 0]);
		float y = *(const float*)(&model.buffers[0].data[offset + 4]);
		mesh->vertices[currentVertexIndex].texCoord = Vector2f(x, y);
		mesh->vertices[currentVertexIndex].color = Colorf(1.0f, 1.0f, 1.0f, 1.0f);
		currentVertexIndex++;
		offset += sizeof(float) * 2;
	}

	mesh->indices = std::vector<unsigned int>();
	mesh->indices.reserve(indexBufferSize);

	int currentIndexBufferIndex = 0;
	offset = model.bufferViews[indicesInBufferViewIndex].byteOffset;

	if (indicesDataType != DataType::UNSIGNED_SHORT &&
		indicesDataType != DataType::UNSIGNED_INT)
	{
		Debug::LogFatal("Index buffer has to be of type UNSIGNED SHORT or UNSIGNED INT");
	}

	while (currentIndexBufferIndex < indexBufferSize)
	{
		if (indicesDataType == DataType::UNSIGNED_SHORT)
		{
			unsigned short i = *(const unsigned short*)(&model.buffers[0].data[offset + 0]);
			mesh->indices.emplace_back(i);
			currentIndexBufferIndex++;
			offset += sizeof(unsigned short);
			continue;
		}
		else if (indicesDataType == DataType::UNSIGNED_INT)
		{
			unsigned int i = *(const unsigned int*)(&model.buffers[0].data[offset + 0]);
			mesh->indices.emplace_back(i);
			currentIndexBufferIndex++;
			offset += sizeof(unsigned int);
			continue;
		}
	}
}