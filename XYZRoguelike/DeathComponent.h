#pragma once
#include "Component.h"

namespace XYZRoguelike
{
	class CharacterStatsComponent;

	class DeathComponent : public XYZEngine::Component
	{
	  public:
		DeathComponent(XYZEngine::GameObject* gameObject);
		
		void SetDestroyOnDeath(bool newDestroyOnDeath);
		void Update(float deltaTime) override;
		void Render() override;

	  private:
		CharacterStatsComponent* stats = nullptr;
		bool isDeathStarted = false;
		bool destroyOnDeath = false;

		void Die();
		void DisableCharacterComponents();
	};
}
