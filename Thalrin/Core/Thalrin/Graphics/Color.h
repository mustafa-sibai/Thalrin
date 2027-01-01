#pragma once
#include <string>
#include <ostream>
#include <array>
#include <Thalrin/API.h>

namespace Thalrin::Graphics
{
	template<typename T>
	class Color
	{
	public:
		T r;
		T g;
		T b;
		T a;

		Color();
		Color(T value);
		Color(T r, T g, T b, T a);
		~Color();

		Color operator+(const Color& right) const;
		Color operator-(const Color& right) const;
		Color operator*(const Color& right) const;
		Color operator/(const Color& right) const;

		Color& operator+=(const Color& right);
		Color& operator-=(const Color& right);
		Color& operator*=(const Color& right);
		Color& operator/=(const Color& right);

		std::array<T, 4> ToArray() const;
	};

	using Colorf = Color<float>;
	using Colori = Color<int>;
}

#include "Color.inl"