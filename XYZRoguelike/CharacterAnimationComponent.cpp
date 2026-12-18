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

		if (state == CharacterState::Death) // Запрещаем переключение на другие состояния после смерти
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
			SetDirectionFromVector(velocity);
		}

		if (isMoving)
		{
			state = CharacterState::Walk;
		}
		else
		{
			state = CharacterState::Idle;
		}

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

	void CharacterAnimationComponent::PlayDeath() // Смерть имеет приоритет над всеми анимациями
	{
		if (state == CharacterState::Death)
		{
			return;
		}
		state = CharacterState::Death;
		
		if (animation != nullptr) // Прерываем текущую анимацию и запускаем анимацию смерти
		{
			animation->Stop();
			animation->Play("Death");
		}
	}

	void CharacterAnimationComponent::SetDirectionFromVector(const XYZEngine::Vector2Df& vector)
	{
		if (std::abs(vector.x) == 0 && std::abs(vector.y) == 0) // При нулевом векторе сохраняем последнее направление
		{
			return;
		}
		
		if (std::abs(vector.x) > std::abs(vector.y)) // Выьираем направление по преобладающей скорости. При диагональном движении и
		                                             // равных значениях приоритет - вертикаль
		{
			if (vector.x > 0.f)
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
			if (vector.y > 0.f)
			{
				direction = CharacterDirection::Up;
			}
			else
			{
				direction = CharacterDirection::Down;
			}
		}

		if (renderer != nullptr)
		{
			renderer->FlipX(direction == CharacterDirection::Left); // Исходный спрайт смотрит вправо, зеркалим его
		}
	}

	bool CharacterAnimationComponent::IsDeathAnimationFinished() const
	{
		if (state != CharacterState::Death) // Анимация смерти ещё не запущена
		{
			return false;
		}
		if (animation == nullptr)
		{
			return true;
		}

		return animation->IsFinished() || !animation->IsPlaying();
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

	void CharacterAnimationComponent::SetSwingAngle(float newAngle)
	{
		swingAngle = newAngle;
	}

	void CharacterAnimationComponent::SetRotationOffset(float newOffset)
	{
		rotationOffset = newOffset;
	}


	void CharacterAnimationComponent::UpdateWeaponPosition()
	{
		if (weaponTransform == nullptr)
		{
			return;
		}

		weaponTransform->SetLocalPosition(GetWeaponHandPosition());

		switch (direction)
		{
		case XYZRoguelike::CharacterDirection::Down:
			weaponTransform->SetLocalRotation(-90.f + rotationOffset);
			break;
		case XYZRoguelike::CharacterDirection::Up:
			weaponTransform->SetLocalRotation(90.f + rotationOffset);
			break;
		case XYZRoguelike::CharacterDirection::Left:
			weaponTransform->SetLocalRotation(180.f + rotationOffset);
			break;
		case XYZRoguelike::CharacterDirection::Right:
			weaponTransform->SetLocalRotation(0.f + rotationOffset);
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

		const float progress = animation->GetProgress(); // Получаем прогресс анимации

		const float currentAngle = baseAngle + swingAngle / 2.f - swingAngle * progress;
		// constexpr float pi = 3.14159265f;
		// const float radians = currentAngle * pi / 180.f;  // Переводим углы в радианы

		// const float x = weaponRadius * std::cos(radians); // Преобразуем координаты в декартовы:
		// const float y = weaponRadius * std::sin(radians); // косинус - смещение по Х, синус - по Y

		weaponTransform->SetLocalPosition(GetWeaponHandPosition());       // Перемещаем оружие по дуге относительно персонажа
		weaponTransform->SetLocalRotation(currentAngle + rotationOffset); // Синхронизируем поворот спрайта с углом взмаха
	}

	XYZEngine::Vector2Df CharacterAnimationComponent::GetWeaponHandPosition() const
	{
		switch (direction) // Изменение				Смещение
		{
		case XYZRoguelike::CharacterDirection::Down: // Увеличение Х				Вправо
			return {-8.f, -5.f};
		case XYZRoguelike::CharacterDirection::Up: // Уменьшение Х				Влево
			return {5.f, -5.f};
		case XYZRoguelike::CharacterDirection::Left: // Увеличение Y				Вверх
			return {-1.f, -5.f};
		case XYZRoguelike::CharacterDirection::Right: // Уменьшение Y				Вниз
			return {1.f, -5.f};
		default:
			return {0.f, 0.f};
		}
	}
}
