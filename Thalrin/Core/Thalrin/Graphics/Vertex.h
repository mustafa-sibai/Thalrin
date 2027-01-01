#pragma once
#include <Thalrin/Math/Vector2.h>
#include <Thalrin/Math/Vector3.h>
#include <Thalrin/Graphics/Color.h>

namespace Thalrin::Graphics
{
	using namespace Thalrin::Math;

	// The letters name the attributes: P = position, N = normal, T = texture coordinate, C = color

	struct PNTCVertex
	{
		Vector3f position;
		Vector3f normal;
		Vector2f texCoord;
		Colorf color;
	};

	struct PNTVertex
	{
		Vector3f position;
		Vector3f normal;
		Vector2f texCoord;
	};

	struct PNCVertex
	{
		Vector3f position;
		Vector3f normal;
		Colorf color;
	};

	struct PTVertex
	{
		Vector3f position;
		Vector2f texCoord;
	};

	struct PCVertex
	{
		Vector3f position;
		Colorf color;
	};

	struct PVertex
	{
		Vector3f position;
	};
}