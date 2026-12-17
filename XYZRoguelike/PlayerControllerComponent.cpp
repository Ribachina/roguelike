#include "PlayerControllerComponent.h"
#include "GameObject.h"
#include "InputComponent.h"
#include "RigidbodyComponent.h"
#include "AudioComponent.h"
#include "Vector.h"
#include "ResourceSystem.h"
#include "AttackComponent.h"
#include "GameWorld.h"
#include <cassert>
#include "Logger.h"
#include "CharacterAnimationComponent.h"
#include "WeaponPickupComponent.h"
#include <TransformComponent.h>
#include <limits>
#include <cmath>

namespace XYZRoguelike
{
	PlayerControllerComponent::PlayerControllerComponent(XYZEngine::GameObject* gameObject) : Component(gameObject)
	{
		input = gameObject->GetComponent<XYZEngine::InputComponent>();
		rigidbody = gameObject->GetComponent<XYZEngine::RigidbodyComponent>();
		audio = gameObject->GetComponent<XYZEngine::AudioComponent>();
		stepSound = XYZEngine::ResourceSystem::Instance()->GetSoundBufferShared("step_01");

		attack = gameObject->GetComponent<AttackComponent>();
		assert(attack != nullptr && "AttackComponent is required for PlayerControllerComponent");
	}

	void PlayerControllerComponent::Update(float deltaTime)
	{
		float horizontal = input->GetHorizontalAxis();
		float vertical = input->GetVerticalAxis();

		XYZEngine::Vector2Df direction{horizontal, vertical};

		rigidbody->SetLinearVelocity(direction * moveSpeed);

		const bool isMoving = horizontal != 0.f || vertical != 0.f;
		if (isMoving)
		{
			stepTimer += deltaTime;

			if (stepTimer >= stepInterval)
			{
				if (stepSound != nullptr)
				{
					audio->SetBuffer(*stepSound);
					audio->Play();
				}

				stepTimer = 0.f;
			}
		}
		else
		{
			stepTimer = 0.f;
		}

		const bool attackPressed = input->IsKeyPressed(sf::Keyboard::Space);
		if (attackPressed && !attackWasPressed)
		{
			XYZEngine::GameObject* enemy = XYZEngine::GameWorld::Instance()->FindGameObject("Enemy");

			if (enemy != nullptr && attack != nullptr)
			{
				if (attack->TryAttack(enemy))
				{
					auto characterAnimation = gameObject->GetComponent<XYZRoguelike::CharacterAnimationComponent>();

					if (characterAnimation != nullptr)
					{
						characterAnimation->PlayAttack();
					}
					else
					{
						LOG_WARNING("CharacterAnimationComponent not found");
					}
				}
			}
		}
		attackWasPressed = attackPressed;

		const bool pickupPressed = input->IsKeyPressed(sf::Keyboard::E);
		if (pickupPressed && !pickupWasPressed)
		{
			TryPickupWeapon();
		}
		pickupWasPressed = pickupPressed;
	}
	void PlayerControllerComponent::Render()
	{
	}
	void PlayerControllerComponent::TryPickupWeapon()
	{
		auto transform = gameObject->GetComponent<XYZEngine::TransformComponent>();
		if (transform == nullptr)
		{
			return;
		}

		auto playerPosition = transform->GetWorldPosition();

		WeaponPickupComponent* nearest = nullptr; // Компонент близь лежащего оружия
		float nearestDistance = std::numeric_limits<float>::max();
		
		const auto& objects = XYZEngine::GameWorld::Instance()->GetGameObjects();
		for (auto object : objects)
		{
			auto pickup = object->GetComponent<WeaponPickupComponent>();
			if (pickup == nullptr)
			{
				continue;
			}

			auto transformPickupWeapon = object->GetComponent<XYZEngine::TransformComponent>();
			if (transformPickupWeapon == nullptr)
			{
				continue;
			}
			auto weaponPosition = transformPickupWeapon->GetWorldPosition();

			float dx = weaponPosition.x - playerPosition.x;
			float dy = weaponPosition.y - playerPosition.y;
			float distance = std::sqrt(dx * dx + dy * dy);
			if (distance < nearestDistance)
			{
				nearestDistance = distance;
				nearest = pickup;
			}

			LOG_INFO("Weapon found: " + pickup->GetWeaponData().name);
		}

		if (nearest != nullptr)
		{
			nearest->TryPickup(gameObject);
		}
	}
}