#include "Enemy.h"
#include "GameWorld.h"
#include "GameObject.h"
#include "PlayerSearchComponent.h"
#include "EnemyChaseComponent.h"
#include "CharacterStatsComponent.h"
#include "AttackComponent.h"
#include "EnemyAttackComponent.h"
#include "DeathComponent.h"

namespace XYZRoguelike
{
	Enemy::Enemy()
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Enemy");
	}

	XYZEngine::GameObject* Enemy::GetGameObject()
	{
		return gameObject;
	}

	void Enemy::SetupAI(float detectionRadius, float moveSpeed)
	{
		playerSearch = gameObject->AddComponent<PlayerSearchComponent>();
		playerSearch->SetDetectionRadius(detectionRadius);

		auto chase = gameObject->AddComponent<EnemyChaseComponent>();
		chase->SetMoveSpeed(moveSpeed);
	}

	void Enemy::SetupStats(int healthPoints, int armor, bool destroyOnDeath)
	{
		stats = gameObject->AddComponent<CharacterStatsComponent>();

		stats->SetHealthPoints(healthPoints);
		stats->SetArmor(armor);

		enemyDeath = gameObject->AddComponent<DeathComponent>();
		enemyDeath->SetDestroyOnDeath(destroyOnDeath);
	}

	void Enemy::SetupAttack(int damage, float attackRange, float attackCooldown)
	{
		attack = gameObject->AddComponent<AttackComponent>();

		attack->SetDamage(damage);
		attack->SetAttackRange(attackRange);
		attack->SetAttackCooldown(attackCooldown);
	}

	void Enemy::SetupEnemyAttack()
	{
		enemyAttack = gameObject->AddComponent<EnemyAttackComponent>();

		enemyAttack->SetPlayerSearch(playerSearch);
		enemyAttack->SetAttack(attack);
	}
}