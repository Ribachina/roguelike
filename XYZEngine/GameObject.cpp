#include "pch.h"
#include "GameObject.h"
#include "Component.h"
#include "TransformComponent.h"
#include "Logger.h"
#include <algorithm>

namespace XYZEngine
{
	GameObject::GameObject()
	{
		name = "GameObject";
		AddComponent<TransformComponent>();
	}

	GameObject::GameObject(std::string newName)
	{
		name = newName;
		AddComponent<TransformComponent>();
	}

	GameObject::~GameObject()
	{
		for (auto component : components)
		{
			delete component;
		}
		components.clear();
		children.clear();
	}

	std::string GameObject::GetName() const
	{
		return name;
	}

	void GameObject::Print(int depth) const
	{
		std::cout << std::string(depth * 2, ' ') << GetName() << std::endl;
		for (auto& component : components)
		{
			std::cout << std::string(depth * 2, ' ') << "::" << component << std::endl;
		}

		for (GameObject* child : children)
		{
			child->Print(depth + 1);
		}
	}

	void GameObject::Update(float deltaTime)
	{
		for (auto& component : components)
		{
			if (component->IsEnabled())
			{
				component->Update(deltaTime);
			}
		}
	}

	void GameObject::Render()
	{
		for (auto& component : components)
		{
			if (component->IsEnabled())
			{
				component->Render();
			}
		}
	}

	void GameObject::SetRenderLayer(RenderLayer layer)
	{
		renderLayer = layer;
	}

	RenderLayer GameObject::GetRenderLayer() const
	{
		return renderLayer;
	}

	void GameObject::AddChild(GameObject* child)
	{
		children.push_back(child);
	}

	void GameObject::RemoveChild(GameObject* child)
	{
		children.erase(std::remove_if(children.begin(), children.end(), [child](GameObject* obj) { return obj == child; }), children.end());
	}

	void GameObject::RemoveComponent(Component* component)
	{
		if (component == nullptr)
		{
			return;
		}

		auto it = std::find(components.begin(), components.end(), component);
		if (it == components.end())
		{
			return;
		}

		if (dynamic_cast<TransformComponent*>(component) != nullptr)
		{
			LOG_WARNING("Cannot remove TransformComponent");
			return;
		}

		components.erase(it); // Удаляем указатель из вектора

		delete component; // Вызываем дестуруктор объекта
		std::cout << "Deleted component";
	}
}