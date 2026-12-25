#include "LevelExitComponent.h"
#include <utility>
#include "GameWorld.h"
#include <SFML/Window/Keyboard.hpp>
#include "CharacterStatsComponent.h"

namespace XYZRoguelike
{
	LevelExitComponent::LevelExitComponent(XYZEngine::GameObject* gameObject)
		: Component(gameObject)
	{
		transform = gameObject->GetComponent<XYZEngine::TransformComponent>();
		fWasPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::F);
	}

	void LevelExitComponent::Update(float deltaTime)
	{
		const bool fPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::F);
		if (fPressed && !fWasPressed)
		{
			TryInteract();
		}

		fWasPressed = fPressed;
	}

	void LevelExitComponent::Render()
	{

	}

	void LevelExitComponent::SetExitCallback(std::function<void()> callback)
	{
		exitCallback = std::move(callback);
	}

	void LevelExitComponent::SetUnlocked(bool unlocked)
	{
		isUnlocked = unlocked;
	}
	void LevelExitComponent::TryActivate()
	{
		if (!isUnlocked || isActivated || !exitCallback)
		{
			return;			// Возвращаемся, если выход заблокирован, уже активирован или Callback НЕ установлен
		}
		isActivated = true; // Защищаемся от повторной активации
		exitCallback();		// Выполняем сохранённое действие
	}
	
	void LevelExitComponent::TryInteract()
	{
		if (transform == nullptr || !isUnlocked || isActivated)
		{
			return;
		}

		auto player = XYZEngine::GameWorld::Instance()->FindGameObject("Player"); // Находим игрока
		if (player == nullptr)
		{
			return;
		}

		auto playerTransform = player->GetComponent<XYZEngine::TransformComponent>();
		if (playerTransform == nullptr)
		{
			return;
		}

		auto stats = player->GetComponent<CharacterStatsComponent>();
		if (stats == nullptr || stats->IsDead()) // Игрок должен быть жив для перехода на другой уровень
		{
			return;
		}

		auto playerPosition = playerTransform->GetWorldPosition(); // Находим координаты игрока
		auto exitPosition = transform->GetWorldPosition();         // Находим координаты выхода
		auto difference = playerPosition - exitPosition;

		float distance = difference.GetLength();
		if (distance <= activationRadius) // Игрок находится у выхода и нажал F
		{
			TryActivate();
		}
	}
}


