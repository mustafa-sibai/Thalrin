#include "Matrix4.h"
#include <string.h>

namespace Thalrin::Math
{
	/*
		This matrix class uses column major memory layout with column major vectors.
		This class assums you will do your matrix and vector multiplication in this order.
		M = Iv
		Where M is the new matrix. I is the identity matrix. v is the vector matrix.
		This will match GLSL column major memory layout.

		This matrix class also uses a left handed coordinates system

		index         value                 layout
		0  4  8  12   M11  M12  M13  M14    Xx Yx Zx Tx
		1  5  9  13   M21  M22  M23  M24    Xy Yy Zy Ty
		2  6  10 14   M31  M32  M33  M34    Xz Yz Zz Tz
		3  7  11 15   M41  M42  M43  M44    0  0  0  1

		C++ array indices		[0,   1,   2,   3  ], [4,   5,   6,   7  ], [8,   9,   10,  11 ]  [12,  13,  14,  15 ]
		Column major indexing	[M11, M21, M31, M41], [M12, M22, M32, M42], [M13, M23, M33, M43]  [M14, M24, M34, M44]
	*/

	Matrix4::Matrix4()
	{
		memset(elements, 0, sizeof(float) * Size);
	}

	Matrix4::Matrix4(const Vector4f& column1, const Vector4f& column2, const Vector4f& column3, const Vector4f& column4)
	{
		elements[0 + 0 * ColumnSize] = column1.x;
		elements[1 + 0 * ColumnSize] = column1.y;
		elements[2 + 0 * ColumnSize] = column1.z;
		elements[3 + 0 * ColumnSize] = column1.w;

		elements[0 + 1 * ColumnSize] = column2.x;
		elements[1 + 1 * ColumnSize] = column2.y;
		elements[2 + 1 * ColumnSize] = column2.z;
		elements[3 + 1 * ColumnSize] = column2.w;

		elements[0 + 2 * ColumnSize] = column3.x;
		elements[1 + 2 * ColumnSize] = column3.y;
		elements[2 + 2 * ColumnSize] = column3.z;
		elements[3 + 2 * ColumnSize] = column3.w;

		elements[0 + 3 * ColumnSize] = column4.x;
		elements[1 + 3 * ColumnSize] = column4.y;
		elements[2 + 3 * ColumnSize] = column4.z;
		elements[3 + 3 * ColumnSize] = column4.w;
	}

	Matrix4::~Matrix4()
	{}

	Matrix4 Matrix4::Identity()
	{
		Matrix4 identityMatrix;

		identityMatrix.elements[0 + 0 * ColumnSize] = 1.0;
		identityMatrix.elements[1 + 1 * ColumnSize] = 1.0;
		identityMatrix.elements[2 + 2 * ColumnSize] = 1.0;
		identityMatrix.elements[3 + 3 * ColumnSize] = 1.0;

		return identityMatrix;
	}

	Matrix4 Matrix4::Translate(const Vector3f& translation)
	{
		Matrix4 translateMatrix = Matrix4::Identity();

		translateMatrix.elements[0 + 3 * ColumnSize] = translation.x;
		translateMatrix.elements[1 + 3 * ColumnSize] = translation.y;
		translateMatrix.elements[2 + 3 * ColumnSize] = translation.z;

		return translateMatrix;
	}

	Matrix4 Matrix4::Scale(const Vector3f& scale)
	{
		Matrix4 scaleMatrix = Matrix4::Identity();

		scaleMatrix.elements[0 + 0 * ColumnSize] = scale.x;
		scaleMatrix.elements[1 + 1 * ColumnSize] = scale.y;
		scaleMatrix.elements[2 + 2 * ColumnSize] = scale.z;

		return scaleMatrix;
	}

	Matrix4 Matrix4::Rotate(float angle, const Vector3f& axis)
	{
		Matrix4 rotationMatrix = Matrix4::Identity();

		float r = Mathf::ToRadians(angle);
		float c = (float)cos(r);
		float s = (float)sin(r);
		float oc = 1.0f - c;

		Vector3f nAxis = axis.Normalize();

		rotationMatrix.elements[0 + 0 * ColumnSize] = nAxis.x * nAxis.x * oc + c;
		rotationMatrix.elements[1 + 0 * ColumnSize] = nAxis.x * nAxis.y * oc + nAxis.z * s;
		rotationMatrix.elements[2 + 0 * ColumnSize] = nAxis.x * nAxis.z * oc - nAxis.y * s;

		rotationMatrix.elements[0 + 1 * ColumnSize] = nAxis.x * nAxis.y * oc - nAxis.z * s;
		rotationMatrix.elements[1 + 1 * ColumnSize] = nAxis.y * nAxis.y * oc + c;
		rotationMatrix.elements[2 + 1 * ColumnSize] = nAxis.y * nAxis.z * oc + nAxis.x * s;

		rotationMatrix.elements[0 + 2 * ColumnSize] = nAxis.x * nAxis.z * oc + nAxis.y * s;
		rotationMatrix.elements[1 + 2 * ColumnSize] = nAxis.y * nAxis.z * oc - nAxis.x * s;
		rotationMatrix.elements[2 + 2 * ColumnSize] = nAxis.z * nAxis.z * oc + c;

		return rotationMatrix;
	}

	Matrix4 Matrix4::Perspective(float fieldOfView, float aspectRatio, float nearZ, float farZ)
	{
		Matrix4 perspectiveMatrix;

		float t = (float)tan(Mathf::ToRadians(fieldOfView * 0.5f));

		perspectiveMatrix.elements[0 + 0 * ColumnSize] = 1.0f / (t * aspectRatio);
		perspectiveMatrix.elements[1 + 1 * ColumnSize] = -1.0f / t;
		perspectiveMatrix.elements[2 + 2 * ColumnSize] = farZ / (farZ - nearZ);
		perspectiveMatrix.elements[3 + 2 * ColumnSize] = 1.0f;
		perspectiveMatrix.elements[2 + 3 * ColumnSize] = -(nearZ * farZ) / (farZ - nearZ);

		return perspectiveMatrix;
	}

	Matrix4 Matrix4::Orthographic(float left, float right, float top, float bottom, float nearZ, float farZ)
	{
		Matrix4 orthographicMatrix = Identity();

		orthographicMatrix.elements[0 + 0 * ColumnSize] = 2.0f / (right - left);
		orthographicMatrix.elements[1 + 1 * ColumnSize] = -2.0f / (top - bottom);
		orthographicMatrix.elements[2 + 2 * ColumnSize] = 1.0f / (farZ - nearZ);
		orthographicMatrix.elements[0 + 3 * ColumnSize] = -((right + left) / (right - left));
		orthographicMatrix.elements[1 + 3 * ColumnSize] = (top + bottom) / (top - bottom);
		orthographicMatrix.elements[2 + 3 * ColumnSize] = -nearZ / (farZ - nearZ);

		return orthographicMatrix;
	}

	Matrix4 Matrix4::Orthographic(const Vector2f& position, const Vector2f& size, float nearZ, float farZ)
	{
		return Orthographic(
			position.x,
			position.x + size.x,
			position.y + size.y,
			position.y,
			nearZ, farZ
		);
	}

	Matrix4 Matrix4::LookAt(const Vector3f& eye, const Vector3f& target, const Vector3f& upVector)
	{
		Matrix4 viewMatrix = Matrix4::Identity();

		Vector3f forward = (target - eye).Normalize();
		Vector3f right = upVector.Cross(forward).Normalize();
		Vector3f up = forward.Cross(right);

		viewMatrix.elements[0 + 0 * ColumnSize] = right.x;
		viewMatrix.elements[0 + 1 * ColumnSize] = right.y;
		viewMatrix.elements[0 + 2 * ColumnSize] = right.z;

		viewMatrix.elements[1 + 0 * ColumnSize] = up.x;
		viewMatrix.elements[1 + 1 * ColumnSize] = up.y;
		viewMatrix.elements[1 + 2 * ColumnSize] = up.z;

		viewMatrix.elements[2 + 0 * ColumnSize] = forward.x;
		viewMatrix.elements[2 + 1 * ColumnSize] = forward.y;
		viewMatrix.elements[2 + 2 * ColumnSize] = forward.z;

		viewMatrix.elements[0 + 3 * ColumnSize] = -right.Dot(eye);
		viewMatrix.elements[1 + 3 * ColumnSize] = -up.Dot(eye);
		viewMatrix.elements[2 + 3 * ColumnSize] = -forward.Dot(eye);

		return viewMatrix;
	}

	Matrix4 Matrix4::Inverse(const Matrix4& m)
	{
		Matrix4 result;

		float temp[16];

		temp[0] = m.elements[5] * m.elements[10] * m.elements[15] -
			m.elements[5] * m.elements[11] * m.elements[14] -
			m.elements[9] * m.elements[6] * m.elements[15] +
			m.elements[9] * m.elements[7] * m.elements[14] +
			m.elements[13] * m.elements[6] * m.elements[11] -
			m.elements[13] * m.elements[7] * m.elements[10];

		temp[4] = -m.elements[4] * m.elements[10] * m.elements[15] +
			m.elements[4] * m.elements[11] * m.elements[14] +
			m.elements[8] * m.elements[6] * m.elements[15] -
			m.elements[8] * m.elements[7] * m.elements[14] -
			m.elements[12] * m.elements[6] * m.elements[11] +
			m.elements[12] * m.elements[7] * m.elements[10];

		temp[8] = m.elements[4] * m.elements[9] * m.elements[15] -
			m.elements[4] * m.elements[11] * m.elements[13] -
			m.elements[8] * m.elements[5] * m.elements[15] +
			m.elements[8] * m.elements[7] * m.elements[13] +
			m.elements[12] * m.elements[5] * m.elements[11] -
			m.elements[12] * m.elements[7] * m.elements[9];

		temp[12] = -m.elements[4] * m.elements[9] * m.elements[14] +
			m.elements[4] * m.elements[10] * m.elements[13] +
			m.elements[8] * m.elements[5] * m.elements[14] -
			m.elements[8] * m.elements[6] * m.elements[13] -
			m.elements[12] * m.elements[5] * m.elements[10] +
			m.elements[12] * m.elements[6] * m.elements[9];

		temp[1] = -m.elements[1] * m.elements[10] * m.elements[15] +
			m.elements[1] * m.elements[11] * m.elements[14] +
			m.elements[9] * m.elements[2] * m.elements[15] -
			m.elements[9] * m.elements[3] * m.elements[14] -
			m.elements[13] * m.elements[2] * m.elements[11] +
			m.elements[13] * m.elements[3] * m.elements[10];

		temp[5] = m.elements[0] * m.elements[10] * m.elements[15] -
			m.elements[0] * m.elements[11] * m.elements[14] -
			m.elements[8] * m.elements[2] * m.elements[15] +
			m.elements[8] * m.elements[3] * m.elements[14] +
			m.elements[12] * m.elements[2] * m.elements[11] -
			m.elements[12] * m.elements[3] * m.elements[10];

		temp[9] = -m.elements[0] * m.elements[9] * m.elements[15] +
			m.elements[0] * m.elements[11] * m.elements[13] +
			m.elements[8] * m.elements[1] * m.elements[15] -
			m.elements[8] * m.elements[3] * m.elements[13] -
			m.elements[12] * m.elements[1] * m.elements[11] +
			m.elements[12] * m.elements[3] * m.elements[9];

		temp[13] = m.elements[0] * m.elements[9] * m.elements[14] -
			m.elements[0] * m.elements[10] * m.elements[13] -
			m.elements[8] * m.elements[1] * m.elements[14] +
			m.elements[8] * m.elements[2] * m.elements[13] +
			m.elements[12] * m.elements[1] * m.elements[10] -
			m.elements[12] * m.elements[2] * m.elements[9];

		temp[2] = m.elements[1] * m.elements[6] * m.elements[15] -
			m.elements[1] * m.elements[7] * m.elements[14] -
			m.elements[5] * m.elements[2] * m.elements[15] +
			m.elements[5] * m.elements[3] * m.elements[14] +
			m.elements[13] * m.elements[2] * m.elements[7] -
			m.elements[13] * m.elements[3] * m.elements[6];

		temp[6] = -m.elements[0] * m.elements[6] * m.elements[15] +
			m.elements[0] * m.elements[7] * m.elements[14] +
			m.elements[4] * m.elements[2] * m.elements[15] -
			m.elements[4] * m.elements[3] * m.elements[14] -
			m.elements[12] * m.elements[2] * m.elements[7] +
			m.elements[12] * m.elements[3] * m.elements[6];

		temp[10] = m.elements[0] * m.elements[5] * m.elements[15] -
			m.elements[0] * m.elements[7] * m.elements[13] -
			m.elements[4] * m.elements[1] * m.elements[15] +
			m.elements[4] * m.elements[3] * m.elements[13] +
			m.elements[12] * m.elements[1] * m.elements[7] -
			m.elements[12] * m.elements[3] * m.elements[5];

		temp[14] = -m.elements[0] * m.elements[5] * m.elements[14] +
			m.elements[0] * m.elements[6] * m.elements[13] +
			m.elements[4] * m.elements[1] * m.elements[14] -
			m.elements[4] * m.elements[2] * m.elements[13] -
			m.elements[12] * m.elements[1] * m.elements[6] +
			m.elements[12] * m.elements[2] * m.elements[5];

		temp[3] = -m.elements[1] * m.elements[6] * m.elements[11] +
			m.elements[1] * m.elements[7] * m.elements[10] +
			m.elements[5] * m.elements[2] * m.elements[11] -
			m.elements[5] * m.elements[3] * m.elements[10] -
			m.elements[9] * m.elements[2] * m.elements[7] +
			m.elements[9] * m.elements[3] * m.elements[6];

		temp[7] = m.elements[0] * m.elements[6] * m.elements[11] -
			m.elements[0] * m.elements[7] * m.elements[10] -
			m.elements[4] * m.elements[2] * m.elements[11] +
			m.elements[4] * m.elements[3] * m.elements[10] +
			m.elements[8] * m.elements[2] * m.elements[7] -
			m.elements[8] * m.elements[3] * m.elements[6];

		temp[11] = -m.elements[0] * m.elements[5] * m.elements[11] +
			m.elements[0] * m.elements[7] * m.elements[9] +
			m.elements[4] * m.elements[1] * m.elements[11] -
			m.elements[4] * m.elements[3] * m.elements[9] -
			m.elements[8] * m.elements[1] * m.elements[7] +
			m.elements[8] * m.elements[3] * m.elements[5];

		temp[15] = m.elements[0] * m.elements[5] * m.elements[10] -
			m.elements[0] * m.elements[6] * m.elements[9] -
			m.elements[4] * m.elements[1] * m.elements[10] +
			m.elements[4] * m.elements[2] * m.elements[9] +
			m.elements[8] * m.elements[1] * m.elements[6] -
			m.elements[8] * m.elements[2] * m.elements[5];

		float determinant = m.elements[0] * temp[0] + m.elements[1] * temp[4] + m.elements[2] * temp[8] + m.elements[3] * temp[12];
		determinant = 1.0f / determinant;

		for (int i = 0; i < Size; i++) {
			result.elements[i] = temp[i] * determinant;
		}

		return result;
	}

	const Vector3f Matrix4::GetTranslationVector() const
	{
		return Vector3f(elements[0 + 3 * ColumnSize], elements[1 + 3 * ColumnSize], elements[2 + 3 * ColumnSize]);
	}

	const Vector3f Matrix4::GetRotationVector() const
	{
		return Vector3f();
	}

	const Vector3f Matrix4::GetScaleVector() const
	{
		Vector3f x = Vector3f(elements[0], elements[1], elements[2]);
		Vector3f y = Vector3f(elements[4], elements[5], elements[6]);
		Vector3f z = Vector3f(elements[8], elements[9], elements[10]);

		return Vector3f(x.Magnitude(), y.Magnitude(), z.Magnitude());
	}

	Matrix4 Matrix4::Multiply(const Matrix4& matrixA, const Matrix4& matrixB)
	{
		Matrix4 newMatrix;

		for (unsigned int row = 0; row < RowSize; row++)
		{
			for (unsigned int col = 0; col < ColumnSize; col++)
			{
				for (unsigned int e = 0; e < RowSize; e++)
					newMatrix.elements[e + row * RowSize] += matrixA.elements[col + row * ColumnSize] * matrixB.elements[e + col * ColumnSize];
			}
		}

		return newMatrix;
	}
}