#include "MainMenuScene.h"
#include "MainMenuComponent.h"
#include "DungeonLevel.h"
#include "GameWorld.h"
#include "GameObject.h"
#include "ResourceSystem.h"
#include "RenderSystem.h"
#include "RenderLayer.h"

namespace XYZRoguelike
{
	MainMenuScene::MainMenuScene(std::shared_ptr<DungeonLevel> dungeonLevel) 
		: dungeonLevel(dungeonLevel)
	{
	}

	void MainMenuScene::Start()
	{
		// Восстанавливаем координаты интерфейса после выхода из игры
		auto& window = XYZEngine::RenderSystem::Instance()->GetMainWindow();
		window.setView(sf::View(sf::FloatRect(0.f, 0.f, 1280.f, 720.f)));

		menuObject = XYZEngine::GameWorld::Instance()->CreateGameObject("MainMenu");
		menuObject->SetRenderLayer(XYZEngine::RenderLayer::UI);

		auto menuComponent = menuObject->AddComponent<MainMenuComponent>();
		menuComponent->SetMenuScene(this);

		sf::Music* menuMusic = XYZEngine::ResourceSystem::Instance()->GetMusic("music_menu");
		if (menuMusic != nullptr)
		{
			menuMusic->setLoop(true);
			menuMusic->play();
		}
	}

	void MainMenuScene::Restart()
	{
		Stop();
		Start();
	}

	void MainMenuScene::Stop()
	{
		sf::Music* menuMusic = XYZEngine::ResourceSystem::Instance()->GetMusic("music_menu");
		if (menuMusic != nullptr)
		{
			menuMusic->stop();
		}

		if (menuObject != nullptr)
		{
			XYZEngine::GameWorld::Instance()->DestroyGameObject(menuObject);
			menuObject = nullptr;
		}
	}

	void MainMenuScene::StartGame()
	{
		Stop();

		if (dungeonLevel != nullptr)
		{
			dungeonLevel->StartNewGame();
		}
	}
}