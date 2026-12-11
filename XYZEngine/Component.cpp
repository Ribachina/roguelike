#include "pch.h"
#include "Component.h"
#include <iostream>

namespace XYZEngine
{
	Component::Component(GameObject* gameObject) : gameObject(gameObject)
	{
	}
	Component::~Component()
	{
		std::cout << "Deleted component: " << this << std::endl;
	}
	void Component::SetEnabled(bool newEnabled)
	{
		enabled = newEnabled;
	}
	bool Component::IsEnabled() const
	{
		return enabled;
	}
	GameObject* Component::GetGameObject()
	{
		return gameObject;
	}
} // namespace XYZEngine