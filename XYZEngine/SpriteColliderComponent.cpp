#include "pch.h"
#include "SpriteColliderComponent.h"
#include <cassert>
#include "Logger.h"

namespace XYZEngine
{
	SpriteColliderComponent::SpriteColliderComponent(GameObject* gameObject) : ColliderComponent(gameObject)
	{
		spriteRenderer = gameObject->GetComponent<SpriteRendererComponent>();

		assert(spriteRenderer != nullptr && "SpriteRendererComponent is required for SpriteColiderComponent"); // Обязан иметь SpriteRenderer

		if (spriteRenderer == nullptr)
		{
			LOG_ERROR("SpriteRendererComponent is required for SpriteColliderComponent");

			gameObject->RemoveComponent(this);
			return;
		}

		sprite = spriteRenderer->GetSprite();
		PhysicsSystem::Instance()->Subscribe(this); // Регистрируем коллайдер в физической системе, чтобы он учавствоввал в проверках столкновений
	}
	SpriteColliderComponent::~SpriteColliderComponent()
	{
		PhysicsSystem::Instance()->Unsubscribe(this);
	}

	void SpriteColliderComponent::Update(float deltaTime)
	{
		RefreshBounds(); // Обновляем границы коллайдера при обновлении компонента
	}
	void SpriteColliderComponent::Render()
	{
		/*sf::RectangleShape rectangle(sf::Vector2f(bounds.width, bounds.height));
		rectangle.setPosition(bounds.left, bounds.top);
		rectangle.setFillColor(sf::Color::Transparent);
		rectangle.setOutlineColor(sf::Color::White);
		rectangle.setOutlineThickness(4);

		RenderSystem::Instance()->Render(rectangle);*/
	}
	void SpriteColliderComponent::RefreshBounds()
	{
		if (spriteRenderer == nullptr || sprite == nullptr)
		{
			return;
		}

		spriteRenderer->SyncTransform();    // Синхронизируем спрайт с текущим положением игрового объекта
		bounds = sprite->getGlobalBounds(); // Получаем прямоугольные границы спрайта в мировых координатах
	}
}