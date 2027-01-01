#pragma once
#include <Thalrin/Graphics/Mesh.h>

class GLTFImporter
{
public:
	GLTFImporter() = default;
	~GLTFImporter() = default;
	static void ParseGLTFFileFormat(Thalrin::Graphics::Mesh* mesh);
};

