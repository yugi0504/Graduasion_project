#include "Transform.h"
#include "Dxlib.h"

void Transform::SetPosition(const Vector3& value)
{
	position = value;
	NotifyChanged();
}

void Transform::SetRotation(const Vector3& value)
{
	rotation = value;
	NotifyChanged();
}

void Transform::SetScale(const Vector3& value)
{
	scale = value;
	NotifyChanged();
}

void Transform::SetOnChanged(std::function<void()> callback)
{
	m_onChanged = callback;
}

void Transform::NotifyChanged()
{
    if (m_onChanged)
    {
        m_onChanged();
    }
}