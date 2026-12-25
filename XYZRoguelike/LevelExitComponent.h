#pragma once
#include <functional>
#include <Component.h>
#include <TransformComponent.h>


namespace XYZRoguelike
{
	class LevelExitComponent : public XYZEngine::Component
	{
	  public:
		LevelExitComponent(XYZEngine::GameObject* gameObject);

		void Update(float deltaTime) override;
		void Render() override;

		void SetExitCallback(std::function<void()> callback);
		void SetUnlocked(bool unlocked);
		void TryActivate();
	
	private:
		std::function<void()> exitCallback; // Действие при активации выхода
		bool isUnlocked = true;				// Доступен ли выход
		bool isActivated = false;			// Был ли выход уже активирован
		bool fWasPressed = false;

		XYZEngine::TransformComponent* transform = nullptr;
		float activationRadius = 20.f;

		void TryInteract();
	};
}

