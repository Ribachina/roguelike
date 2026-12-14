#include "CharacterAnimationComponent.h"
#include <GameObject.h>
#include <cmath>

namespace XYZRoguelike
{
	CharacterAnimationComponent::CharacterAnimationComponent(XYZEngine::GameObject* gameObject) : Component(gameObject)
	{
		animation = gameObject->GetComponent<XYZEngine::AnimationComponent>();
		rigidbody = gameObject->GetComponent<XYZEngine::RigidbodyComponent>();
		renderer = gameObject->GetComponent<XYZEngine::SpriteRendererComponent>();
	}

	void CharacterAnimationComponent::Update(float deltaTime)
	{
		if (animation == nullptr || rigidbody == nullptr || renderer == nullptr)
		{
			return;
		}

		auto velocity = rigidbody->GetLinearVelocity(); // Используем velocity вместо ввода, чтобы компонент мог
		                                                // работать и с Player и с Enemy
		constexpr float movementThreshold = 0.01f;      // Игнорируем низкие значения скорости
		const bool isMoving = std::abs(velocity.x) > movementThreshold || std::abs(velocity.y) > movementThreshold;

		if (isMoving) // Обновляем направление только при движении
		{
			if (std::abs(velocity.x) > std::abs(velocity.y)) // Выьираем направление по преобладающей скорости. При диагональном движении и
			                                                 // равных значениях приоритет - вертикаль
			{
				if (velocity.x > 0.f)
				{
					direction = CharacterDirection::Right;
				}
				else
				{
					direction = CharacterDirection::Left;
				}
			}
			else
			{
				if (velocity.y > 0.f)
				{
					direction = CharacterDirection::Up;
				}
				else
				{
					direction = CharacterDirection::Down;
				}
			}
		}

		renderer->FlipX(direction == CharacterDirection::Left); // Исходный спрайт смотрит вправо, зеркалим его
		switch (direction)
		{
		case CharacterDirection::Down:
			if (isMoving)
			{
				animation->Play("WalkDown");
			}
			else
			{
				animation->Play("IdleDown");
			}
			break;
		case CharacterDirection::Up:
			if (isMoving)
			{
				animation->Play("WalkUp");
			}
			else
			{
				animation->Play("IdleUp");
			}
			break;
		case CharacterDirection::Left:
			if (isMoving)
			{
				animation->Play("WalkSide");
			}
			else
			{
				animation->Play("IdleSide");
			}
			break;
		case CharacterDirection::Right:
			if (isMoving)
			{
				animation->Play("WalkSide");
			}
			else
			{
				animation->Play("IdleSide");
			}
			break;
		default:
			break;
		}
	}

	void CharacterAnimationComponent::Render()
	{
	}

}
