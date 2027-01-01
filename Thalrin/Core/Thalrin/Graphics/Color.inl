#include <array>
#include <ostream>
#include <string>
#include <type_traits>
#include <Thalrin/Math/Mathf.h>
#include <Thalrin/Math/Random.h>

namespace Thalrin::Graphics
{
	template<typename T>
	Color<T>::Color() :
		r(0), g(0), b(0), a(0)
	{}

	template<typename T>
	Color<T>::Color(T value) :
		r(value), g(value), b(value), a(value)
	{}

	template<typename T>
	Color<T>::Color(T r, T g, T b, T a) :
		r(r), g(g), b(b), a(a)
	{}

	template<typename T>
	Color<T>::~Color()
	{}

	template<typename T>
	Color<T> Color<T>::operator+(const Color& other) const
	{
		return Color(r + other.r, g + other.g, b + other.b, a + other.a);
	}

	template<typename T>
	Color<T> Color<T>::operator-(const Color& other) const
	{
		return Color(r - other.r, g - other.g, b - other.b, a - other.a);
	}

	template<typename T>
	Color<T> Color<T>::operator*(const Color& other) const
	{
		return Color(r * other.r, g * other.g, b * other.b, a * other.a);
	}

	template<typename T>
	Color<T> Color<T>::operator/(const Color& other) const
	{
		return Color(r / other.r, g / other.g, b / other.b, a / other.a);
	}

	template<typename T>
	Color<T>& Color<T>::operator+=(const Color& right)
	{
		r += right.r;
		g += right.g;
		b += right.b;
		a += right.a;
		return *this;
	}

	template<typename T>
	Color<T>& Color<T>::operator-=(const Color& right)
	{
		r -= right.r;
		g -= right.g;
		b -= right.b;
		a -= right.a;
		return *this;
	}

	template<typename T>
	Color<T>& Color<T>::operator*=(const Color& right)
	{
		r *= right.r;
		g *= right.g;
		b *= right.b;
		a *= right.a;
		return *this;
	}

	template<typename T>
	Color<T>& Color<T>::operator/=(const Color& right)
	{
		r /= right.r;
		g /= right.g;
		b /= right.b;
		a /= right.a;
		return *this;
	}

	template<typename T>
	std::array<T, 4> Color<T>::ToArray() const
	{
		return { r, g, b, a };
	}

	template<typename T>
	Color<float> Color<T>::ToColorf() const
	{
		if constexpr (std::is_integral_v<T>)
			return Color<float>(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
		else
			return Color<float>((float)r, (float)g, (float)b, (float)a);
	}

	template<typename T>
	Color<int> Color<T>::ToColori() const
	{
		if constexpr (std::is_integral_v<T>)
		{
			return Color<int>((int)r, (int)g, (int)b, (int)a);
		}
		else
		{
			const auto convert = [](T value) { return (int)(Math::Mathf::Clamp<T>(value, 0, 1) * 255 + 0.5f); };

			return Color<int>(convert(r), convert(g), convert(b), convert(a));
		}
	}

	template<typename T>
	Color<T> Color<T>::Random()
	{
		if constexpr (std::is_integral_v<T>)
		{
			const int r = Math::Random::Range(0, 255);
			const int g = Math::Random::Range(0, 255);
			const int b = Math::Random::Range(0, 255);

			return Color(r, g, b, 255);
		}
		else
		{
			const float r = Math::Random::Range(0.0f, 1.0f);
			const float g = Math::Random::Range(0.0f, 1.0f);
			const float b = Math::Random::Range(0.0f, 1.0f);

			return Color(r, g, b, 1.0f);
		}
	}

	template<typename T>
	std::string operator+(const std::string& left, const Color<T>& right)
	{
		return left + "{" + std::to_string(right.r) + ", " + std::to_string(right.g) + ", " + std::to_string(right.b) + ", " + std::to_string(right.a) + "}";
	}

	template<typename T>
	std::string operator+(const Color<T>& left, const std::string& right)
	{
		return "{" + std::to_string(left.r) + ", " + std::to_string(left.g) + ", " + std::to_string(left.b) + ", " + std::to_string(left.a) + "}" + right;
	}

	template<typename T>
	std::ostream& operator<<(std::ostream& os, const Color<T>& color)
	{
		return os << "{" << color.r << ", " << color.g << ", " << color.b << ", " << color.a << "}";
	}
}