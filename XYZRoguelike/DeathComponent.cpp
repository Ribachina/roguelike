#include "DeathComponent.h"
#include "CharacterStatsComponent.h"
#include <GameObject.h>
#include "GameWorld.h"
#include "Logger.h"

namespace XYZRoguelike
{
	DeathComponent::DeathComponent(XYZEngine::GameObject* gameObject) 
		: Component(gameObject)
	{
		stats = gameObject->GetComponent<CharacterStatsComponent>();
	}

	void DeathComponent::SetDestroyOnDeath(bool newDestroyOnDeath)
	{
		destroyOnDeath = newDestroyOnDeath;
	}

	void DeathComponent::Update(float deltaTime)
	{
		if (stats == nullptr || isDeathStarted)
		{
			return;
		}
		if (stats->IsDead())
		{
			Die();
		}
	}
	void DeathComponent::Render()
	{

	}
	void DeathComponent::Die()
	{
		isDeathStarted = true;

		LOG_INFO(gameObject->GetName() + " died");

		if (destroyOnDeath)
		{
			XYZEngine::GameWorld::Instance()->DestroyGameObject(gameObject);
		}
	}
} // namespace XYZRoguelike
