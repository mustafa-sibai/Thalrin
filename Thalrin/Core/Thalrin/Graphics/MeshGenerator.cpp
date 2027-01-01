#include "MeshGenerator.h"
#include <Thalrin/Graphics/Mesh.h>

namespace Thalrin::Graphics
{
	Mesh* MeshGenerator::GenerateTriangle(float size)
	{
		Mesh* mesh = new Mesh();

		float h = size * 0.5f;
		mesh->vertices =
		{
			{ Vector3f(0,  h, 0), Vector3f(0, 0, -1), Vector2f(0.5f, 0), Colorf(1, 1, 1, 1) }, // Top
			{ Vector3f(h, -h, 0), Vector3f(0, 0, -1), Vector2f(1, 1), Colorf(1, 1, 1, 1) },   // Bottom-right
			{ Vector3f(-h, -h, 0), Vector3f(0, 0, -1), Vector2f(0, 1), Colorf(1, 1, 1, 1) }    // Bottom-left
		};

		mesh->indices =
		{
			0, 1, 2
		};

		return mesh;
	}

	Mesh* MeshGenerator::GenerateQuad(float width, float height)
	{
		Mesh* mesh = new Mesh();

		float hw = width * 0.5f;
		float hh = height * 0.5f;

		mesh->vertices =
		{
			{ Vector3f(-hw,  hh, 0), Vector3f(0, 0, -1), Vector2f(0, 0), Colorf(1, 1, 1, 1) }, // Top-left
			{ Vector3f(hw,  hh, 0), Vector3f(0, 0, -1), Vector2f(1, 0), Colorf(1, 1, 1, 1) }, // Top-right
			{ Vector3f(hw, -hh, 0), Vector3f(0, 0, -1), Vector2f(1, 1), Colorf(1, 1, 1, 1) }, // Bottom-right
			{ Vector3f(-hw, -hh, 0), Vector3f(0, 0, -1), Vector2f(0, 1), Colorf(1, 1, 1, 1) }, // Bottom-left
		};

		mesh->indices =
		{
			0, 1, 2,
			2, 3, 0
		};

		return mesh;
	}

	Mesh* MeshGenerator::GenerateFoliageTwoSidedQuad(float width, float height)
	{
		Mesh* mesh = new Mesh();

		const float hw = width * 0.5f;

		mesh->vertices =
		{
			// Front face (normal -Z)
			{ Vector3f(-hw, height, 0), Vector3f(0, 0, -1), Vector2f(0, 0), Colorf(1,1,1,1) }, // TL
			{ Vector3f(hw, height, 0), Vector3f(0, 0, -1), Vector2f(1, 0), Colorf(1,1,1,1) }, // TR
			{ Vector3f(hw, 0,   0), Vector3f(0, 0, -1), Vector2f(1, 1), Colorf(1,1,1,1) }, // BR
			{ Vector3f(-hw, 0,   0), Vector3f(0, 0, -1), Vector2f(0, 1), Colorf(1,1,1,1) }, // BL

			// Back face (normal +Z)
			{ Vector3f(-hw, height, 0), Vector3f(0, 0,  1), Vector2f(0, 0), Colorf(1,1,1,1) }, // TL
			{ Vector3f(hw, height, 0), Vector3f(0, 0,  1), Vector2f(1, 0), Colorf(1,1,1,1) }, // TR
			{ Vector3f(hw, 0,   0), Vector3f(0, 0,  1), Vector2f(1, 1), Colorf(1,1,1,1) }, // BR
			{ Vector3f(-hw, 0,   0), Vector3f(0, 0,  1), Vector2f(0, 1), Colorf(1,1,1,1) }  // BL
		};

		mesh->indices =
		{
			// Front
			0, 1, 2, 2, 3, 0,

			// Back (reverse winding)
			5, 4, 7, 7, 6, 5
		};

		return mesh;
	}

	Mesh* MeshGenerator::GeneratePlane(float width, float height, int widthSegments, int heightSegments)
	{
		return nullptr;
	}

	Mesh* MeshGenerator::GenerateCube(float size, const Colorf& color, bool randomColoredSides)
	{
		Mesh* mesh = new Mesh();

		const float h = size * 0.5f;

		// 24 verts: 4 per face so normals/UVs are correct per face.
		mesh->vertices =
		{
			// Front (-Z)
			{ Vector3f(-h,  h, -h), Vector3f(0, 0, -1), Vector2f(0, 0), color }, // 0
			{ Vector3f(h,  h, -h), Vector3f(0, 0, -1), Vector2f(1, 0), color }, // 1
			{ Vector3f(h, -h, -h), Vector3f(0, 0, -1), Vector2f(1, 1), color }, // 2
			{ Vector3f(-h, -h, -h), Vector3f(0, 0, -1), Vector2f(0, 1), color }, // 3

			// Back (+Z)
			{ Vector3f(h,  h,  h), Vector3f(0, 0, 1), Vector2f(0, 0), color }, // 4
			{ Vector3f(-h,  h,  h), Vector3f(0, 0, 1), Vector2f(1, 0), color }, // 5
			{ Vector3f(-h, -h,  h), Vector3f(0, 0, 1), Vector2f(1, 1), color }, // 6
			{ Vector3f(h, -h,  h), Vector3f(0, 0, 1), Vector2f(0, 1), color }, // 7

			// Right (+X)
			{ Vector3f(h,  h, -h), Vector3f(1, 0, 0), Vector2f(0, 0), color }, // 8
			{ Vector3f(h,  h,  h), Vector3f(1, 0, 0), Vector2f(1, 0), color }, // 9
			{ Vector3f(h, -h,  h), Vector3f(1, 0, 0), Vector2f(1, 1), color }, // 10
			{ Vector3f(h, -h, -h), Vector3f(1, 0, 0), Vector2f(0, 1), color }, // 11

			// Left (-X)
			{ Vector3f(-h,  h,  h), Vector3f(-1, 0, 0), Vector2f(0, 0), color }, // 12
			{ Vector3f(-h,  h, -h), Vector3f(-1, 0, 0), Vector2f(1, 0), color }, // 13
			{ Vector3f(-h, -h, -h), Vector3f(-1, 0, 0), Vector2f(1, 1), color }, // 14
			{ Vector3f(-h, -h,  h), Vector3f(-1, 0, 0), Vector2f(0, 1), color }, // 15

			// Top (+Y)
			{ Vector3f(-h,  h,  h), Vector3f(0, 1 ,0), Vector2f(0, 0), color }, // 16
			{ Vector3f(h,  h,  h), Vector3f(0, 1, 0), Vector2f(1, 0), color }, // 17
			{ Vector3f(h,  h, -h), Vector3f(0, 1, 0), Vector2f(1, 1), color }, // 18
			{ Vector3f(-h,  h, -h), Vector3f(0, 1, 0), Vector2f(0, 1), color }, // 19

			// Bottom (-Y)
			{ Vector3f(-h, -h, -h), Vector3f(0, -1, 0), Vector2f(0, 0), color }, // 20
			{ Vector3f(h, -h, -h), Vector3f(0, -1, 0), Vector2f(1, 0), color }, // 21
			{ Vector3f(h, -h,  h), Vector3f(0, -1, 0), Vector2f(1, 1), color }, // 22
			{ Vector3f(-h, -h,  h), Vector3f(0, -1, 0), Vector2f(0, 1), color }, // 23
		};

		if (randomColoredSides)
		{
			// Every 4 vertices are one side
			for (size_t i = 0; i < mesh->vertices.size(); i += 4)
			{
				const Colorf sideColor = Colorf::Random();

				for (size_t j = 0; j < 4; j++)
				{
					mesh->vertices[i + j].color = sideColor;
				}
			}
		}

		mesh->indices =
		{
			// Front
			0, 1, 2,  2, 3, 0,
			// Back
			4, 5, 6,  6, 7, 4,
			// Right
			8, 9,10, 10,11, 8,
			// Left
			12,13,14, 14,15,12,
			// Top
			16,17,18, 18,19,16,
			// Bottom
			20,21,22, 22,23,20
		};

		return mesh;
	}

	Mesh* MeshGenerator::GenerateSphere(float radius, uint32_t slicesCount, uint32_t stackCount)
	{
		Mesh* mesh = new Mesh();

		// A sphere needs at least 3 slices and 2 stacks
		slicesCount = Mathf::Max(slicesCount, 3u);
		stackCount = Mathf::Max(stackCount, 2u);

		// Precompute angle step (in radians)
		const float angleY = Mathf::PI() / (float)stackCount;        // 180 degrees / stackCount
		const float angleX = (2.0f * Mathf::PI()) / (float)slicesCount; // 360 degrees / slicesCount

		// We duplicate the seam column (slicesCount + 1) so indexing is clean and UVs wrap
		mesh->vertices.reserve((stackCount + 1) * (slicesCount + 1));
		mesh->indices.reserve(stackCount * slicesCount * 6);

		for (uint32_t j = 0; j <= stackCount; ++j)
		{
			const float phi = angleY * (float)j;  // 0..PI
			const float sinPhi = std::sinf(phi);
			const float cosPhi = std::cosf(phi);

			// Sphere "ring" at this latitude
			const float ringRadius = radius * sinPhi;
			const float y = radius * cosPhi;

			for (uint32_t i = 0; i <= slicesCount; ++i) // <= to duplicate seam
			{
				const float theta = angleX * (float)i; // 0..2PI
				const float sinTheta = std::sinf(theta);
				const float cosTheta = std::cosf(theta);

				const float x = ringRadius * cosTheta;
				const float z = ringRadius * sinTheta;

				Vector3f position(x, y, z);

				// Normal for a sphere centered at origin is just normalized position.
				// Since position length is radius (except radius=0), normal = position / radius.
				// (Avoid division by zero just in case radius is changed.)
				Vector3f normal;
				if (radius > 0)
					normal = Vector3f(position.x / radius, position.y / radius, position.z / radius);
				else
					normal = Vector3f(0, 1, 0);

				// Optional UVs (nice to have; you can ignore in shader if you want)
				const float u = (float)i / (float)slicesCount;
				const float v = (float)j / (float)stackCount;

				Vector2f uv(u, v);
				Colorf color(1, 1, 1, 1);

				mesh->vertices.push_back({ position, normal, uv, color });
			}
		}

		// rowVerts = number of vertices per ring row
		const uint32_t rowVerts = slicesCount + 1;

		for (uint32_t j = 0; j < stackCount; ++j)
		{
			for (uint32_t i = 0; i < slicesCount; ++i)
			{
				const uint32_t a = (j * rowVerts) + i;
				const uint32_t b = ((j + 1) * rowVerts) + i;
				const uint32_t c = b + 1;
				const uint32_t d = a + 1;

				// Two triangles per quad.
				mesh->indices.push_back(a);
				mesh->indices.push_back(c);
				mesh->indices.push_back(b);

				mesh->indices.push_back(a);
				mesh->indices.push_back(d);
				mesh->indices.push_back(c);
			}
		}

		return mesh;
	}

	Mesh* MeshGenerator::GenerateCylinder(float radius, float height, int sectorCount, int stackCount)
	{
		return nullptr;
	}
}