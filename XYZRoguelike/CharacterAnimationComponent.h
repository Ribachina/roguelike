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

	// Компонент управления анимациями персонажа
	// Определяет направление по velocity RigidbodyComponent
	// И выбирает соответствующую анимацию
	class CharacterAnimationComponent : public XYZEngine::Component
	{
	  public:
		CharacterAnimationComponent(XYZEngine::GameObject* gameObject);
		void Update(float deltaTime) override;
		void Render() override;

	  private:
		XYZEngine::AnimationComponent* animation = nullptr;      // Компонент воспроизведения анимации
		XYZEngine::RigidbodyComponent* rigidbody = nullptr;      // Источник данных о velocity
		XYZEngine::SpriteRendererComponent* renderer = nullptr;  // Зеркальное отражение спрайта
		CharacterDirection direction = CharacterDirection::Down; // Последнее направление персонажа
	};
}
