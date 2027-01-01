#pragma once
#include <cstdint>
#include <vector>
#include <Thalrin/Graphics/Vertex.h>

namespace Thalrin::Graphics
{
	struct Mesh
	{
		std::vector<PNTCVertex> vertices;
		std::vector<uint32_t> indices;

		Mesh()
		{}

		Mesh(const std::vector<PNTCVertex>& vertices,
			const std::vector<uint32_t>& indices) :
			vertices(vertices),
			indices(indices)
		{}
	};
}