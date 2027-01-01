#include <array>
#include <string>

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