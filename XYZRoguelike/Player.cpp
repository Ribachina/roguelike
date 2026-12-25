#include "Player.h"
#include <ResourceSystem.h>
#include <SpriteColliderComponent.h>
#include "AudioComponent.h"
#include "PlayerControllerComponent.h"
#include "CharacterStatsComponent.h"
#include "AttackComponent.h"
#include "DeathComponent.h"
#include <AnimationComponent.h>
#include "CharacterAnimationComponent.h"
#include "WeaponComponent.h"
#include "WeaponPresets.h"
#include "RenderLayer.h"

namespace XYZRoguelike
{
	Player::Player()
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Player");
		auto playerRenderer = gameObject->AddComponent<XYZEngine::SpriteRendererComponent>();

		playerRenderer->SetTexture(*XYZEngine::ResourceSystem::Instance()->GetTextureShared("knight"));
		playerRenderer->SetPixelSize(32, 32);

		auto weapon = XYZEngine::GameWorld::Instance()->CreateGameObject("Weapon"); // Создаём отдельный объект Weapon
		weapon->SetRenderLayer(XYZEngine::RenderLayer::EquippedWeapons);

		auto weaponRenderer = weapon->AddComponent<XYZEngine::SpriteRendererComponent>();
		weaponRenderer->SetTexture(*XYZEngine::ResourceSystem::Instance()->GetTextureShared("wall_01"));
		weaponRenderer->SetPixelSize(32, 6);

		auto playerAnimation = gameObject->AddComponent<XYZEngine::AnimationComponent>(); // Создание компонента для воспроизведения анимаций
		playerAnimation->AddAnimation("IdleDown", {"knight_idle_down", 1, 0.2f, true});
		playerAnimation->AddAnimation("IdleSide", {"knight_idle_side", 1, 0.2f, true});
		playerAnimation->AddAnimation("IdleUp", {"knight_idle_up", 1, 0.2f, true});

		playerAnimation->AddAnimation("WalkDown", {"knight_walk_down", 4, 0.2f, true});
		playerAnimation->AddAnimation("WalkSide", {"knight_walk_side", 4, 0.2f, true});
		playerAnimation->AddAnimation("WalkUp", {"knight_walk_up", 4, 0.2f, true});

		playerAnimation->AddAnimation("AttackDown", {"knight_walk_down", 4, 0.1f, false});
		playerAnimation->AddAnimation("AttackUp", {"knight_walk_up", 4, 0.1f, false});
		playerAnimation->AddAnimation("AttackSide", {"knight_walk_side", 4, 0.1f, false});

		playerAnimation->AddAnimation("Death", {"knight_death", 4, 0.2f, false});

		playerAnimation->Play("IdleDown"); // Начальная анимация - рыцарь смотрит вниз

		auto playerCamera = gameObject->AddComponent<XYZEngine::CameraComponent>();
		playerCamera->SetWindow(&XYZEngine::RenderSystem::Instance()->GetMainWindow());
		playerCamera->SetBaseResolution(1280, 720);

		auto playerInput = gameObject->AddComponent<XYZEngine::InputComponent>();

		auto transform = gameObject->GetComponent<XYZEngine::TransformComponent>();

		auto body = gameObject->AddComponent<XYZEngine::RigidbodyComponent>();

		auto collider = gameObject->AddComponent<XYZEngine::SpriteColliderComponent>();

		auto playerAudio = gameObject->AddComponent<XYZEngine::AudioComponent>();

		auto transformWeapon = weapon->GetComponent<XYZEngine::TransformComponent>();
		transformWeapon->SetParent(transform); // Делаем оружие дочерним объектом игрока, чтобы оно перемещалось с игроком
		transformWeapon->SetLocalPosition(18.f, 0.f);

		auto stats = gameObject->AddComponent<CharacterStatsComponent>();
		stats->SetHealthPoints(100);
		stats->SetArmor(0);

		auto playerAttack = gameObject->AddComponent<AttackComponent>();

		auto playerController = gameObject->AddComponent<PlayerControllerComponent>();

		auto playerAnimationComponent = gameObject->AddComponent<CharacterAnimationComponent>(); // Компонент управления анимациями, только после
		                                                                                         // PlayerControllerComponent!!!
		playerAnimationComponent->SetWeaponTransform(transformWeapon);

		auto playerWeapon = gameObject->AddComponent<WeaponComponent>();
		playerWeapon->SetWeaponObject(weapon);

		auto playerDeath = gameObject->AddComponent<DeathComponent>();
	}

	XYZEngine::GameObject* Player::GetGameObject()
	{
		return gameObject;
	}
}