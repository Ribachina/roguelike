#pragma once
#include <Component.h>
#include <AnimationComponent.h>
#include <RigidbodyComponent.h>
#include <SpriteRendererComponent.h>

namespace XYZRoguelike
{
	enum class CharacterDirection // Направление персонажа
	{
		Down,
		Up,
		Left,
		Right
	};

	enum class CharacterState // Состояния персонажа
	{
		Idle,
		Walk,
		Attack,
		Death
	};

	// Компонент управления анимациями персонажа
	// Определяет направление по velocity RigidbodyComponent
	// И выбирает соответствующую анимацию
	class CharacterAnimationComponent : public XYZEngine::Component
	{
	  public:
		CharacterAnimationComponent(XYZEngine::GameObject* gameObject);
		void Update(float deltaTime) override;
		void Render() override;

		void PlayAttack();										  // Переводит персонажа в Attack и запускает "одноразовую" анимацию с учётом направления

		void SetWeaponTransform(XYZEngine::TransformComponent* newWeaponTransform);

		void SetWeaponRadius(float newRadius);
		void SetSwingAngle(float newAngle);

	  private:
		XYZEngine::AnimationComponent* animation = nullptr;       // Компонент воспроизведения анимации
		XYZEngine::RigidbodyComponent* rigidbody = nullptr;       // Источник данных о velocity
		XYZEngine::SpriteRendererComponent* renderer = nullptr;   // Зеркальное отражение спрайта
		CharacterDirection direction = CharacterDirection::Down;  // Последнее направление персонажа
		CharacterState state = CharacterState::Idle;			  // Текущее состояние персонажа

		XYZEngine::TransformComponent* weaponTransform = nullptr; // Компонент трансформации оружия в руках
		void UpdateWeaponPosition();							  // Устанавливает исходное положение и угол оружия. Восстанавливает положение после атаки
		void UpdateWeaponAttack();								  // Обновление положения оружия во время атаки по дуге

		float weaponRadius = 18.f;								  // Расстояние от центра персонажа до оружия
		float swingAngle = 120.f;								  // Ширина дуги взмаха в градусах
	};
}
