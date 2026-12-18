#pragma once

namespace XYZEngine
{
	class GameObject;
}

namespace XYZRoguelike
{

	class CharacterStatsComponent;
	class AttackComponent;
	class EnemyAttackComponent;
	class PlayerSearchComponent;
	class DeathComponent;

	// Класс для врагов. Создаём GameObject и делаем общую настройку через SetupAI (радиус обнаружения, скорость
	// перемещения)
	class Enemy
	{
	  public:
		virtual ~Enemy() = default;

		XYZEngine::GameObject* GetGameObject();

	  protected:
		Enemy();

		void SetupAI(float detectionRadius, float moveSpeed);
		void SetupStats(int healthPoints, int armor, bool destroyOnDeath); // Здоровье, броня и исчезает ли после смерти
		void SetupAttack(int damage, float attackRange, float attackCooldown);

		XYZEngine::GameObject* gameObject = nullptr;
		CharacterStatsComponent* stats = nullptr;
		AttackComponent* attack = nullptr;
		EnemyAttackComponent* enemyAttack = nullptr;
		PlayerSearchComponent* playerSearch = nullptr;
		DeathComponent* enemyDeath = nullptr;

		void SetupEnemyAttack();
	};
}
