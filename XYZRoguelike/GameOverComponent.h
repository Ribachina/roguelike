#pragma once
#include <Component.h>
#include <SFML/Graphics.hpp>
#include "Menu.h"
#include "ResourceSystem.h"
#include <functional>

namespace XYZRoguelike
{
	class GameOverComponent : public XYZEngine::Component
	{
	  public:
		GameOverComponent(XYZEngine::GameObject* gameObject);

		void Update(float deltaTime) override;
		void Render() override;

		void SetPlayer(XYZEngine::GameObject* newPlayer);

		void SetRestartCallback(std::function<void()> callback);
		void SetMainMenuCallback(std::function<void()> callback);

	  private:
		XYZEngine::GameObject* player = nullptr;
		bool isVisible = false;
		sf::Sprite background;
		sf::Font font;
		Menu menu;

		bool upWasPressed = false;
		bool downWasPressed = false;
		bool enterWasPressed = false;

		void UpdateMenuInput();

		std::function<void()> restartCallback;  // Вызывается при выборе перезапуска уровня
		std::function<void()> mainMenuCallback; // Вызывается при выборе главного меню
	};
}
