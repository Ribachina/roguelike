#include "GameResources.h"
#include "ResourceSystem.h"
#include "Logger.h"

namespace XYZRoguelike
{
	void GameResources::Load()
	{
		LOG_INFO("Loading game resources");

		auto resources = XYZEngine::ResourceSystem::Instance();

		resources->LoadTexture("floor", "Resources/Textures/floor.png");
		resources->LoadTexture("wall_01", "Resources/Textures/wall_01.png");
		resources->LoadTexture("rat", "Resources/Textures/rat.png");
		resources->LoadTexture("knight", "Resources/Textures/knight.png");
		resources->LoadSoundBuffer("hurt_01", "Resources/Sounds/hurt_01.ogg");
		resources->LoadSoundBuffer("step_01", "Resources/Sounds/step_01.wav");
		resources->LoadMusic("music_menu", "Resources/Musics/music_menu.ogg");
		resources->LoadMusic("music_game", "Resources/Musics/music_game.ogg");

		resources->LoadTextureMap("knight_idle_down", "Resources/Textures/knight_idle_down.png", {32u, 32u}, 1,
		                          false); // Загрузка карты текстур анимации рыцаря
		resources->LoadTextureMap("knight_idle_side", "Resources/Textures/knight_idle_side.png", {32u, 32u}, 1, false); // Размер кадра 32 на 32
		resources->LoadTextureMap("knight_idle_up", "Resources/Textures/knight_idle_up.png", {32u, 32u}, 1, false);     // Idle - 1 кадр, Walk - 4 кадра
		resources->LoadTextureMap("knight_walk_down", "Resources/Textures/knight_walk_down.png", {32u, 32u}, 4, false); // Сглаживание отключено
		resources->LoadTextureMap("knight_walk_side", "Resources/Textures/knight_walk_side.png", {32u, 32u}, 4, false); // knight_ для идентификации
		resources->LoadTextureMap("knight_walk_up", "Resources/Textures/knight_walk_up.png", {32u, 32u}, 4, false);     // sf::Vector2u запрашивает unsigned int

		resources->LoadTexture("dagger", "Resources/Textures/dagger.png");
		resources->LoadTexture("sword", "Resources/Textures/sword.png");

		LOG_INFO("Game resources loaded");
	}
}