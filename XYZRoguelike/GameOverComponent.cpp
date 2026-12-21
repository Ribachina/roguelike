#include "GameOverComponent.h"
#include "GameObject.h"
#include "ResourceSystem.h"
#include "RenderSystem.h"
#include "CharacterStatsComponent.h"
#include "CharacterAnimationComponent.h"
#include "Logger.h"
#include <utility>

namespace XYZRoguelike
{
	GameOverComponent::GameOverComponent(XYZEngine::GameObject* gameObject) : Component(gameObject)
	{
		auto texture = XYZEngine::ResourceSystem::Instance()->GetTextureShared("game_over");
		if (texture != nullptr)
		{
			background.setTexture(*texture);
		}
		else
		{
			LOG_WARNING("Game over texture not found");
		}

		if (!font.loadFromFile("Resources/Fonts/Roboto-Regular.ttf"))
		{
			LOG_ERROR("Failed to load GameOver font");
			return;
		}

		MenuItem tryAgain;
		tryAgain.text.setString("Try Again");
		tryAgain.text.setFont(font);
		tryAgain.text.setCharacterSize(32);
		tryAgain.selectedColor = sf::Color(230, 180, 110);
		tryAgain.deselectedColor = sf::Color(200, 200, 200);
		tryAgain.onPressCallback = [this](MenuItem&)
		{
			LOG_INFO("Try Again selected");

			if (restartCallback)
			{
				restartCallback();
			}
		};

		MenuItem mainMenu;
		mainMenu.text.setString("Main Menu");
		mainMenu.text.setFont(font);
		mainMenu.text.setCharacterSize(32);
		mainMenu.selectedColor = sf::Color(230, 180, 110);
		mainMenu.deselectedColor = sf::Color(200, 200, 200);
		mainMenu.onPressCallback = [this](MenuItem&)
		{
			LOG_INFO("Main Menu selected");

			if (mainMenuCallback)
			{
				mainMenuCallback();
			}
		};

		MenuItem gameOverMenu;
		gameOverMenu.hintText.setString("GAME OVER");
		gameOverMenu.hintText.setFont(font);
		gameOverMenu.hintText.setCharacterSize(64);
		gameOverMenu.hintText.setStyle(sf::Text::Bold);
		gameOverMenu.hintText.setFillColor(sf::Color(205, 95, 75));
		gameOverMenu.childrenOrientation = Orientation::Vertical;
		gameOverMenu.childrenAlignment = Alignment::Middle;
		gameOverMenu.childrenSpacing = 25.f;
		gameOverMenu.childrens.push_back(tryAgain);
		gameOverMenu.childrens.push_back(mainMenu);
		menu.Init(gameOverMenu);
	}

	void GameOverComponent::Update(float deltaTime)
	{
		if (isVisible)
		{
			UpdateMenuInput();
			return;
		}
		if (player == nullptr)
		{
			return;
		}

		auto stats = player->GetComponent<CharacterStatsComponent>();
		if (stats != nullptr && stats->IsDead())
		{
			auto animation = player->GetComponent<CharacterAnimationComponent>();
			if (animation == nullptr || animation->IsDeathAnimationFinished()) // Показываем экран только после анимации смерти
			{
				isVisible = true;
			}
		}
	}

	void GameOverComponent::Render()
	{
		if (!isVisible || background.getTexture() == nullptr)
		{
			return;
		}

		auto& window = XYZEngine::RenderSystem::Instance()->GetMainWindow();

		const sf::View previousView = window.getView();          // Сохраняем нынешний вид камеры
		sf::View uiView(sf::FloatRect(0.f, 0.f, 1280.f, 720.f)); // Устанавливаем отдельный вид для интерфейса

		window.setView(uiView);
		background.setPosition(0.f, 0.f);
		window.draw(background); // Отображаем экран GameOver

		// Отображаем заголовок экрана окончангия игры
		auto& title = menu.GetCurrentContext().hintText;
		const auto bounds = title.getLocalBounds();
		title.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f); // Вычисляем центр границ текста
		title.setPosition(880.f, 240.f);
		window.draw(title);

		menu.Draw(window, {880.f, 340.f}, {0.5f, 0.f}); // Отрисовываем пункты меню в правой части

		window.setView(previousView); // Восстанавливаем вид камеры
	}

	void GameOverComponent::SetPlayer(XYZEngine::GameObject* newPlayer)
	{
		player = newPlayer;
	}

	void GameOverComponent::SetRestartCallback(std::function<void()> callback)
	{
		restartCallback = std::move(callback);
	}

	void GameOverComponent::SetMainMenuCallback(std::function<void()> callback)
	{
		mainMenuCallback = std::move(callback);
	}

	void GameOverComponent::UpdateMenuInput()
	{
		const bool upPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
		const bool downPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Down);
		const bool enterPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Enter);

		if (upPressed && !upWasPressed)
		{
			menu.SwitchToPreviousMenuItem();
		}
		if (downPressed && !downWasPressed)
		{
			menu.SwitchToNextMenuItem();
		}
		if (enterPressed && !enterWasPressed)
		{
			menu.PressOnSelectedItem();
		}
		upWasPressed = upPressed;
		downWasPressed = downPressed;
		enterWasPressed = enterPressed;
	}
}
