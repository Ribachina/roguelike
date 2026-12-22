// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include "Engine.h"
#include "DeveloperLevel.h"
#include "GameResources.h"
#include "MainMenuScene.h"
#include "Logger.h"
#include <exception>
#include <cstdlib>

using namespace XYZRoguelike;

int main()
{
	XYZEngine::SetupLogger();
	LOG_INFO("Application started");

	try
	{
		XYZEngine::RenderSystem::Instance()->SetMainWindow(new sf::RenderWindow(sf::VideoMode(1280, 720), "XYZRoguelike"));

		GameResources::Load();

		auto developerLevel = std::make_shared<DeveloperLevel>();
		auto mainMenuScene = std::make_shared<MainMenuScene>(developerLevel);
		developerLevel->SetMainMenu(mainMenuScene.get());

		mainMenuScene->Start();

		XYZEngine::Engine::Instance()->Run();

		return 0;
	}
	catch (const std::exception& exception)
	{
		LOG_ERROR(std::string("Fatal error: ") + exception.what());

		return EXIT_FAILURE;
	}

	LOG_INFO("Application finished");

	return EXIT_SUCCESS;
}
