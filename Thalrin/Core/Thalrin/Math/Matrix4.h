#pragma once
#include <Thalrin/Math/Math.h>
#include <Thalrin/API.h>

namespace Thalrin::Math
{
	class THALRIN_API Matrix4
	{
	private:
		static constexpr int ColumnSize = 4;
		static constexpr int RowSize = 4;
		static constexpr int Size = ColumnSize * RowSize;

		float elements[Size];

	public:
		Matrix4();
		Matrix4(const Vector4f& column1, const Vector4f& column2, const Vector4f& column3, const Vector4f& column4);
		~Matrix4();

		static Matrix4 Identity();
		static Matrix4 Translate(const Vector3f& translation);
		static Matrix4 Scale(const Vector3f& scale);
		static Matrix4 Rotate(float angle, const Vector3f& axis);
		static Matrix4 Perspective(float fieldOfView, float aspectRatio, float nearZ, float farZ);
		static Matrix4 Orthographic(const Vector2f& position, const Vector2f& size, float nearZ, float farZ);
		static Matrix4 Orthographic(float left, float right, float top, float bottom, float nearZ, float farZ);
		static Matrix4 LookAt(const Vector3f& eye, const Vector3f& target, const Vector3f& up);

		static Matrix4 Inverse(const Matrix4& m);

		const Vector3f GetTranslationVector() const;
		const Vector3f GetRotationVector() const;
		const Vector3f GetScaleVector() const;
		inline const float* GetElements() const { return elements; }

		friend const Matrix4 operator*(const Matrix4& matrixA, const Matrix4& matrixB) { return Multiply(matrixB, matrixA); }

	private:
		static Matrix4 Multiply(const Matrix4& matrixA, const Matrix4& matrixB);
	};
}