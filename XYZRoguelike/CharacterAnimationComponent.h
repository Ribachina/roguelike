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

		void PlayAttack(); // Переводит персонажа в Attack и запускает "одноразовую" анимацию с учётом направления

		void SetWeaponTransform(XYZEngine::TransformComponent* newWeaponTransform);

		void SetSwingAngle(float newAngle);

		void SetRotationOffset(float newOffset);

		void PlayDeath(); // Переводит персонажа в ссоятоние смерти и запускает одноразовую анимацию

		void SetDirectionFromVector(const XYZEngine::Vector2Df& vector); // Устанавливаем направление персонажа по вектору

		bool IsDeathAnimationFinished() const; // Проверяем, завершилась ли анимация смерти

	  private:
		XYZEngine::AnimationComponent* animation = nullptr;      // Компонент воспроизведения анимации
		XYZEngine::RigidbodyComponent* rigidbody = nullptr;      // Источник данных о velocity
		XYZEngine::SpriteRendererComponent* renderer = nullptr;  // Зеркальное отражение спрайта
		CharacterDirection direction = CharacterDirection::Down; // Последнее направление персонажа
		CharacterState state = CharacterState::Idle;             // Текущее состояние персонажа

		XYZEngine::TransformComponent* weaponTransform = nullptr; // Компонент трансформации оружия в руках
		void UpdateWeaponPosition();                              // Устанавливает исходное положение и угол оружия. Восстанавливает положение после атаки
		void UpdateWeaponAttack(); // Обновление положения оружия во время атаки по дуге. Устанавливает положение и ориентацию оружия

		XYZEngine::Vector2Df GetWeaponHandPosition() const; // Возвращает локальные координаты кисти. Определяет положение кисти

		float swingAngle = 120.f; // Ширина дуги взмаха в градусах

		float rotationOffset = 0.f; // Поправка исходного угла текстуры оружия
	};
}
