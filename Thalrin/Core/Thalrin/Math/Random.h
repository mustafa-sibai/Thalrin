#pragma once
#include <cstdint>
#include <Thalrin/API.h>

namespace Thalrin::Math
{
	class THALRIN_API Random
	{
	public:
		static void SetSeed(uint32_t seed);

		static float Range(float min, float max);
		static int Range(int min, int max);
	};
}