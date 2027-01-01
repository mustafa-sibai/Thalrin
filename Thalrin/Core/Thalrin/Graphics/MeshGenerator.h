#pragma once
#include <cstdint>
#include <Thalrin/Graphics/Color.h>
#include <Thalrin/API.h>

namespace Thalrin::Graphics
{
	struct Mesh;

	class THALRIN_API MeshGenerator
	{
	public:
		static Mesh* GenerateTriangle(float size);
		static Mesh* GenerateQuad(float width, float height);
		static Mesh* GenerateFoliageTwoSidedQuad(float width, float height);
		static Mesh* GeneratePlane(float width, float height, int widthSegments, int heightSegments);
		static Mesh* GenerateCube(float size, const Colorf& color, bool randomColoredSides);
		static Mesh* GenerateSphere(float radius, uint32_t slicesCount, uint32_t stackCount);
		static Mesh* GenerateCylinder(float radius, float height, int sectorCount, int stackCount);
	};
}