#pragma once
#include "Vector3.h"

struct Matrix4x4
{
	// 行列データ
	float m[4][4] = {};

	// 行列演算
	Matrix4x4 operator*(const Matrix4x4& other) const;

	// 座標・方向転換
	Vector3 TransformPoint(const Vector3& point) const;
	Vector3 TransformDirection(const Vector3& direction) const;

	// 基本行列生成
	static Matrix4x4 Identity();

	// 移動・拡大縮小
	static Matrix4x4 CreateTranslation(const Vector3& position);
	static Matrix4x4 CreateScale(const Vector3& scale);

	// 回転
	static Matrix4x4 CreateRotationX(float angle);
	static Matrix4x4 CreateRotationY(float angle);
	static Matrix4x4 CreateRotationZ(float angle);

	// Transform統合
	static Matrix4x4 CreateTransform(const Vector3& position, const Vector3& rotation, const Vector3& scale);

};