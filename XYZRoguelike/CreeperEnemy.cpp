#include "CreeperEnemy.h"
#include "GameObject.h"
#include "ResourceSystem.h"
#include "SpriteRendererComponent.h"
#include "TransformComponent.h"
#include "RigidbodyComponent.h"
#include "SpriteColliderComponent.h"
#include "PlayerSearchComponent.h"
#include "EnemyChaseComponent.h"
#include "CharacterStatsComponent.h"
#include "AnimationComponent.h"
#include "CharacterAnimationComponent.h"

namespace XYZRoguelike
{
	CreeperEnemy::CreeperEnemy() : Enemy()
	{
		auto renderer = gameObject->AddComponent<XYZEngine::SpriteRendererComponent>(); // Визуал криппера
		renderer->SetTexture(*XYZEngine::ResourceSystem::Instance()->GetTextureShared("creeper"));
		renderer->SetPixelSize(32, 32);

		auto creeperAnimation = gameObject->AddComponent<XYZEngine::AnimationComponent>();
		creeperAnimation->AddAnimation("IdleDown", {"creeper_idle_down", 1, 0.2f, true});
		creeperAnimation->AddAnimation("IdleSide", {"creeper_idle_side", 1, 0.2f, true});
		creeperAnimation->AddAnimation("IdleUp", {"creeper_idle_up", 1, 0.2f, true});

		creeperAnimation->AddAnimation("WalkDown", {"creeper_walk_down", 4, 0.2f, true});
		creeperAnimation->AddAnimation("WalkSide", {"creeper_walk_side", 4, 0.2f, true});
		creeperAnimation->AddAnimation("WalkUp", {"creeper_walk_up", 4, 0.2f, true});

		creeperAnimation->AddAnimation("AttackDown", {"creeper_attack_down", 4, 0.1f, false});
		creeperAnimation->AddAnimation("AttackUp", {"creeper_attack_up", 4, 0.1f, false});
		creeperAnimation->AddAnimation("AttackSide", {"creeper_attack_side", 4, 0.1f, false});

		creeperAnimation->AddAnimation("Death", {"creeper_death", 4, 0.2f, false});

		creeperAnimation->Play("IdleDown");

		auto rigidbody = gameObject->AddComponent<XYZEngine::RigidbodyComponent>(); // Тело для движения

		auto collider = gameObject->AddComponent<XYZEngine::SpriteColliderComponent>(); // Коллайдер для столкновений

		SetupAI(250.f, 65.f);        // Радиус обнаружения и скорость
		SetupStats(100, 8, true);    // Здоровье и броня, и труп не остаётся на земле
		SetupAttack(30, 40.f, 1.5f); // Урон, радиуас атаки, перезарядка атаки
		SetupEnemyAttack();

		gameObject->AddComponent<CharacterAnimationComponent>(); // Компопнент выбирает анимацию и направление криппера
	}
}
