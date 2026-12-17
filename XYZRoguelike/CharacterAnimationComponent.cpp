#include "CharacterAnimationComponent.h"
#include <GameObject.h>
#include <cmath>

namespace XYZRoguelike
{
	CharacterAnimationComponent::CharacterAnimationComponent(XYZEngine::GameObject* gameObject) 
		: Component(gameObject)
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

		if (state == CharacterState::Attack && !animation->IsFinished()) // Не прерываем анимацию атаки пока она не завершилась
		{
			UpdateWeaponAttack();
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

		if (isMoving)
		{
			state = CharacterState::Walk;
		}
		else
		{
			state = CharacterState::Idle;
		}

		renderer->FlipX(direction == CharacterDirection::Left); // Исходный спрайт смотрит вправо, зеркалим его
		switch (direction)
		{
		case CharacterDirection::Down:
			if (state == CharacterState::Walk)
			{
				animation->Play("WalkDown");
			}
			else
			{
				animation->Play("IdleDown");
			}
			break;
		case CharacterDirection::Up:
			if (state == CharacterState::Walk)
			{
				animation->Play("WalkUp");
			}
			else
			{
				animation->Play("IdleUp");
			}
			break;
		case CharacterDirection::Left:
			if (state == CharacterState::Walk)
			{
				animation->Play("WalkSide");
			}
			else
			{
				animation->Play("IdleSide");
			}
			break;
		case CharacterDirection::Right:
			if (state == CharacterState::Walk)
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

		UpdateWeaponPosition();
	}

	void CharacterAnimationComponent::Render()
	{
	}

	void CharacterAnimationComponent::PlayAttack()
	{
		if (animation == nullptr)
		{
			return;
		}

		if (state == CharacterState::Attack || state == CharacterState::Death)
		{
			return;
		}

		state = CharacterState::Attack;
		switch (direction)
		{
		case CharacterDirection::Down:
			animation->Play("AttackDown");
			break;
		case CharacterDirection::Up:
			animation->Play("AttackUp");
			break;
		case CharacterDirection::Left:
		case CharacterDirection::Right:
			animation->Play("AttackSide");
			break;
		default:
			break;
		}
	}

	void CharacterAnimationComponent::SetWeaponTransform(XYZEngine::TransformComponent* newWeaponTransform)
	{
		weaponTransform = newWeaponTransform;
	}

	void CharacterAnimationComponent::SetWeaponRadius(float newRadius)
	{
		weaponRadius = newRadius;
	}

	void CharacterAnimationComponent::SetSwingAngle(float newAngle)
	{
		swingAngle = newAngle;
	}

	void CharacterAnimationComponent::UpdateWeaponPosition()
	{
		if (weaponTransform == nullptr)
		{
			return;
		}

		switch (direction)
		{
		case XYZRoguelike::CharacterDirection::Down:
			weaponTransform->SetLocalPosition(0.f, -weaponRadius);
			weaponTransform->SetLocalRotation(-90.f);
			break;
		case XYZRoguelike::CharacterDirection::Up:
			weaponTransform->SetLocalPosition(0.f, weaponRadius);
			weaponTransform->SetLocalRotation(90.f);
			break;
		case XYZRoguelike::CharacterDirection::Left:
			weaponTransform->SetLocalPosition(-weaponRadius, 0.f);
			weaponTransform->SetLocalRotation(180.f);
			break;
		case XYZRoguelike::CharacterDirection::Right:
			weaponTransform->SetLocalPosition(weaponRadius, 0.f);
			weaponTransform->SetLocalRotation(0.f);
			break;
		default:
			break;
		}
	}

	void CharacterAnimationComponent::UpdateWeaponAttack()
	{
		if (weaponTransform == nullptr || animation == nullptr)
		{
			return;
		}
		
		float baseAngle = 0.f; // Угол взмаха зависит от напрвления персонажа

		switch (direction)
		{
		case XYZRoguelike::CharacterDirection::Down:
			baseAngle = -90.f;
			break;
		case XYZRoguelike::CharacterDirection::Up:
			baseAngle = 90.f;
			break;
		case XYZRoguelike::CharacterDirection::Left:
			baseAngle = 180.f;
			break;
		case XYZRoguelike::CharacterDirection::Right:
			baseAngle = 0.f;
			break;
		default:
			break;
		}

		const float progress = animation->GetProgress();  // Получаем прогресс анимации

		const float currentAngle = baseAngle + swingAngle / 2.f - swingAngle * progress;
		constexpr float pi = 3.14159265f;
		const float radians = currentAngle * pi / 180.f;  // Переводим углы в радианы

		const float x = weaponRadius * std::cos(radians); // Преобразуем координаты в декартовы:
		const float y = weaponRadius * std::sin(radians); // косинус - смещение по Х, синус - по Y

		weaponTransform->SetLocalPosition(x, y);		  // Перемещаем оружие по дуге относительно персонажа
		weaponTransform->SetLocalRotation(currentAngle);  // Синхронизируем поворот спрайта с углом взмаха
	}

}
