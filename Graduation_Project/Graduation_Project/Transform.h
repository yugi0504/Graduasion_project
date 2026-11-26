#pragma once

#include "Vector3.h"

#include <functional>

struct Transform
{
	Vector3 position;
	Vector3 rotation;
	Vector3 scale = { 1.0f,1.0f,1.0f };

	/// <summary>
	/// 位置の変更
	/// </summary>
	/// <param name="value">変更値</param>
	void SetPosition(const Vector3& value);
	/// <summary>
	/// 回転の変更
	/// </summary>
	/// <param name="value">変更値</param>
	void SetRotation(const Vector3& value);
	/// <summary>
	/// 拡大率の変更
	/// </summary>
	/// <param name="value">変更値</param>
	void SetScale(const Vector3& value);

	/// <summary>
	/// 変更時に呼び出す関数の登録
	/// </summary>
	/// <param name="callback">変更時の呼び出し</param>
	void SetOnChanged(std::function<void()> callback);

private:
	
	std::function<void()> m_onChanged;
	/// <summary>
	/// 登録された関数の呼び出し
	/// </summary>
	void NotifyChanged();
};