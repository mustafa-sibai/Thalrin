#pragma once

#include <array>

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

		Color<float> ToColorf() const;
		Color<int> ToColori() const;

		static Color Random();
	};

	using Colorf = Color<float>;
	using Colori = Color<int>;
}

#include "Color.inl"