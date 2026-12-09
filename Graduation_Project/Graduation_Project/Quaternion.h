#pragma once

struct Quaternion
{
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
	float w = 1.0f;

	Quaternion operator*(const Quaternion& other) const;

	float Length() const;
	Quaternion Normalized() const;
	Quaternion Conjugate() const;
};