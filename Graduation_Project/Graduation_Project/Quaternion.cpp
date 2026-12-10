#include "Quaternion.h"
#include <cmath>

Quaternion Quaternion::operator*(const Quaternion& other) const
{
	return {
		w * other.x + x * other.w + y * other.z - z * other.y,
		w * other.y - x * other.z + y * other.w + z * other.x,
		w * other.z + x * other.y - y * other.x + z * other.w,
		w * other.w - x * other.x - y * other.y - z * other.z
	};
}

float Quaternion::Length() const
{
	return std::sqrt(
		x * x +
		y * y +
		z * z +
		w * w
	);
}

Quaternion Quaternion::Normalized() const
{
	const float length = Length();

	if (length <= 0.000001f)
	{
		return {};
	}

	return {
		x / length,
		y / length,
		z / length,
		w / length
	};
}

Quaternion Quaternion::Conjugate() const
{
	return {
		-x,
		-y,
		-z,
		w
	};
}

Quaternion Quaternion::FromEuler(const Vector3& eulerAngles)
{
	const float halfX = eulerAngles.x * 0.5f;
	const float halfY = eulerAngles.y * 0.5f;
	const float halfZ = eulerAngles.z * 0.5f;

	const float cosX = std::cos(halfX);
	const float sinX = std::sin(halfX);

	const float cosY = std::cos(halfY);
	const float sinY = std::sin(halfY);

	const float cosZ = std::cos(halfZ);
	const float sinZ = std::sin(halfZ);

	Quaternion rotation;

	rotation.x = sinX * cosY * cosZ - cosX * sinY * sinZ;
	rotation.y = cosX * sinY * cosZ + sinX * cosY * sinZ;
	rotation.z = cosX * cosY * sinZ - sinX * sinY * cosZ;
	rotation.w = cosX * cosY * cosZ + sinX * sinY * sinZ;

	return rotation.Normalized();
}

Matrix4x4 Quaternion::ToMatrix() const
{
	const Quaternion q = Normalized();

	const float xx = q.x * q.x;
	const float yy = q.y * q.y;
	const float zz = q.z * q.z;

	const float xy = q.x * q.y;
	const float xz = q.x * q.z;
	const float yz = q.y * q.z;

	const float wx = q.w * q.x;
	const float wy = q.w * q.y;
	const float wz = q.w * q.z;

	Matrix4x4 matrix = Matrix4x4::Identity();

	matrix.m[0][0] = 1.0f - 2.0f * (yy + zz);
	matrix.m[0][1] = 2.0f * (xy - wz);
	matrix.m[0][2] = 2.0f * (xz + wy);

	matrix.m[1][0] = 2.0f * (xy + wy);
	matrix.m[1][1] = 1.0f - 2.0f * (xx + zz);
	matrix.m[1][2] = 2.0f * (yz - wx);

	matrix.m[2][0] = 2.0f * (xz - wy);
	matrix.m[2][1] = 2.0f * (yz + wx);
	matrix.m[2][2] = 1.0f * 2.0f * (xx + yy);

	return matrix;

}