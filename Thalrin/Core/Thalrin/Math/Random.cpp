#include "Random.h"
#include <random>

namespace Thalrin::Math
{
	static std::mt19937& GetGenerator()
	{
		static std::mt19937 generator(std::random_device{}());
		return generator;
	}

	void Random::SetSeed(uint32_t seed)
	{
		GetGenerator().seed(seed);
	}

	float Random::Range(float min, float max)
	{
		return std::uniform_real_distribution<float>(min, max)(GetGenerator());
	}

	int Random::Range(int min, int max)
	{
		return std::uniform_int_distribution<int>(min, max)(GetGenerator());
	}
}