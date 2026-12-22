#include "pch.h"
#include "SpriteRendererComponent.h"
#include "TransformComponent.h"
#include "RenderSystem.h"

namespace XYZEngine
{
	SpriteRendererComponent::SpriteRendererComponent(GameObject* gameObject) : Component(gameObject)
	{
		sprite = new sf::Sprite();
		scale = {1, -1};
		sprite->setScale({1, -1});
		transform = gameObject->GetComponent<TransformComponent>();
	}

	SpriteRendererComponent::~SpriteRendererComponent()
	{
		if (sprite != nullptr)
		{
			delete sprite;
		}
	}

	void SpriteRendererComponent::Update(float deltaTime)
	{
	}

	void SpriteRendererComponent::Render()
	{
		if (sprite != nullptr)
		{
			SyncTransform(); // Обновляем параметры спрайта перед отрисовкой
			RenderSystem::Instance()->Render(*sprite);
		}
	}

	const sf::Sprite* SpriteRendererComponent::GetSprite() const
	{
		return sprite;
	}

	void SpriteRendererComponent::SetTexture(const sf::Texture& newTexture)
	{
		sprite->setTexture(newTexture);
		auto textureSize = sprite->getTexture()->getSize();
		sprite->setOrigin({0.5f * textureSize.x, 0.5f * textureSize.y});
	}

	void SpriteRendererComponent::SetPixelSize(int newWidth, int newHeight)
	{
		auto originalSize = sprite->getTexture()->getSize();
		scale = {(float)newWidth / (float)originalSize.x, -(float)newHeight / (float)originalSize.y};
	}

	void SpriteRendererComponent::FlipX(bool flip)
	{
		if (flip != isFlipX)
		{
			scale = {-scale.x, scale.y};
			isFlipX = flip;
		}
	}

	void SpriteRendererComponent::FlipY(bool flip)
	{
		if (flip != isFlipY)
		{
			scale = {scale.x, -scale.y};
			isFlipY = flip;
		}
	}

	void SpriteRendererComponent::SetOrigin(float x, float y)
	{
		if (sprite == nullptr || sprite->getTexture() == nullptr)
		{
			return;
		}

		auto textureSize = sprite->getTexture()->getSize();
		sprite->setOrigin(x * textureSize.x, y * textureSize.y);
	}

	// Синхронизируем параметры спрайта SFML с мировыми параматрами игрового объекта
	// Метод используется при отрисовке и обновлении коллайдера.
	void SpriteRendererComponent::SyncTransform()
	{
		if (sprite == nullptr || transform == nullptr)
		{
			return;
		}

		sprite->setPosition(Convert<sf::Vector2f, Vector2Df>(transform->GetWorldPosition())); // Передаём мировую позицю игрового объекта спрайту
		sprite->setRotation(transform->GetWorldRotation());                                   // Синхронизируем угол поворота

		auto transformScale = Convert<sf::Vector2f, Vector2Df>(transform->GetWorldScale()); // Получаем мировой масштаб игрового объекта
		sprite->setScale(
		    {scale.x * transformScale.x, scale.y * transformScale.y}); // Объединяем масштаб спрайта с мировым масштабом объекта, сохраняя размер текстуры
	}
}