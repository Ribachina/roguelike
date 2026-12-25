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

		resources->LoadSoundBuffer("hurt_01", "Resources/Sounds/hurt_01.ogg");
		resources->LoadSoundBuffer("step_01", "Resources/Sounds/step_01.wav");

		resources->LoadMusic("music_menu", "Resources/Musics/music_menu.ogg");
		resources->LoadMusic("music_game", "Resources/Musics/music_game.ogg");

		resources->LoadTexture("knight", "Resources/Textures/knight/knight.png");
		resources->LoadTextureMap("knight_idle_down", "Resources/Textures/knight/knight_idle_down.png", {32u, 32u}, 1,
		                          false); // Загрузка карты текстур анимации рыцаря
		resources->LoadTextureMap("knight_idle_side", "Resources/Textures/knight/knight_idle_side.png", {32u, 32u}, 1, false); // Размер кадра 32 на 32
		resources->LoadTextureMap("knight_idle_up", "Resources/Textures/knight/knight_idle_up.png", {32u, 32u}, 1, false);     // Idle - 1 кадр, Walk - 4 кадра
		resources->LoadTextureMap("knight_walk_down", "Resources/Textures/knight/knight_walk_down.png", {32u, 32u}, 4, false); // Сглаживание отключено
		resources->LoadTextureMap("knight_walk_side", "Resources/Textures/knight/knight_walk_side.png", {32u, 32u}, 4, false); // knight_ для идентификации
		resources->LoadTextureMap("knight_walk_up", "Resources/Textures/knight/knight_walk_up.png", {32u, 32u}, 4,
		                          false); // sf::Vector2u запрашивает unsigned int
		resources->LoadTextureMap("knight_death", "Resources/Textures/knight/knight_death.png", {32u, 32u}, 4, false);

		resources->LoadTexture("dagger", "Resources/Textures/weapon/dagger.png");
		resources->LoadTexture("sword", "Resources/Textures/weapon/sword.png");

		resources->LoadTexture("rat", "Resources/Textures/rat/rat.png");
		resources->LoadTextureMap("rat_idle_down", "Resources/Textures/rat/rat_idle_down.png", {32u, 32u}, 1, false);
		resources->LoadTextureMap("rat_idle_side", "Resources/Textures/rat/rat_idle_side.png", {32u, 32u}, 1, false);
		resources->LoadTextureMap("rat_idle_up", "Resources/Textures/rat/rat_idle_up.png", {32u, 32u}, 1, false);
		resources->LoadTextureMap("rat_walk_down", "Resources/Textures/rat/rat_walk_down.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("rat_walk_side", "Resources/Textures/rat/rat_walk_side.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("rat_walk_up", "Resources/Textures/rat/rat_walk_up.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("rat_death", "Resources/Textures/rat/rat_death.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("rat_attack_down", "Resources/Textures/rat/rat_attack_down.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("rat_attack_up", "Resources/Textures/rat/rat_attack_up.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("rat_attack_side", "Resources/Textures/rat/rat_attack_side.png", {32u, 32u}, 4, false);

		resources->LoadTexture("creeper", "Resources/Textures/creeper/creeper.png");
		resources->LoadTextureMap("creeper_idle_down", "Resources/Textures/creeper/creeper_idle_down.png", {32u, 32u}, 1, false);
		resources->LoadTextureMap("creeper_idle_side", "Resources/Textures/creeper/creeper_idle_side.png", {32u, 32u}, 1, false);
		resources->LoadTextureMap("creeper_idle_up", "Resources/Textures/creeper/creeper_idle_up.png", {32u, 32u}, 1, false);
		resources->LoadTextureMap("creeper_walk_down", "Resources/Textures/creeper/creeper_walk_down.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("creeper_walk_side", "Resources/Textures/creeper/creeper_walk_side.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("creeper_walk_up", "Resources/Textures/creeper/creeper_walk_up.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("creeper_death", "Resources/Textures/creeper/creeper_death.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("creeper_attack_down", "Resources/Textures/creeper/creeper_attack_down.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("creeper_attack_up", "Resources/Textures/creeper/creeper_attack_up.png", {32u, 32u}, 4, false);
		resources->LoadTextureMap("creeper_attack_side", "Resources/Textures/creeper/creeper_attack_side.png", {32u, 32u}, 4, false);

		resources->LoadTexture("game_over", "Resources/Textures/ui/game_over.png"); // Фоновое изображение экрана GameOver

		resources->LoadTexture("stairs_down", "Resources/Textures/dungeon/stairs_down.png"); // Лестница вниз

		LOG_INFO("Game resources loaded");
	}
}