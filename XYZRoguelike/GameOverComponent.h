#pragma once
#include <Component.h>
#include <SFML/Graphics.hpp>
#include "Menu.h"
#include "ResourceSystem.h"

namespace XYZRoguelike
{
	class GameOverComponent : public XYZEngine::Component
	{
	  public:
		GameOverComponent(XYZEngine::GameObject* gameObject);

		void Update(float deltaTime) override;
		void Render() override;

		void SetPlayer(XYZEngine::GameObject* newPlayer);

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
	};
}

