#include "pch.h"
#include "GameWorld.h"
#include <utility>

namespace XYZEngine
{
	GameWorld* GameWorld::Instance()
	{
		static GameWorld world;
		return &world;
	}

	void GameWorld::Update(float deltaTime)
	{
		for (int i = 0; i < gameObjects.size(); i++)
		{
			gameObjects[i]->Update(deltaTime);
		}

		// Обрабатываем столкновения после обновления игровых объектов
		// Чтобы использовать актуальные позиции и границы коллайдеров.
		// Это уменьшает проникновение объектов друг в друга
		// И устраняет дрожание при столконовении
		PhysicsSystem::Instance()->Update();
	}
	void GameWorld::FixedUpdate(float deltaTime)
	{
		fixedCounter += deltaTime;
		if (fixedCounter > PhysicsSystem::Instance()->GetFixedDeltaTime())
		{
			fixedCounter -= PhysicsSystem::Instance()->GetFixedDeltaTime();
			PhysicsSystem::Instance()->Update();
		}
	}
	void GameWorld::Render()
	{
		for (int i = 0; i < gameObjects.size(); i++)
		{
			gameObjects[i]->Render();
		}

		ExecuteDeferredActions(); // Выполняем отложенные действия после завершения удаления объектов
	}
	void GameWorld::LateUpdate()
	{
		for (int i = markedToDestroyGameObjects.size() - 1; i >= 0; i--)
		{
			DestroyGameObjectImmediate(markedToDestroyGameObjects[i]);
		}
	}

	GameObject* GameWorld::CreateGameObject()
	{
		GameObject* newGameObject = new GameObject();
		gameObjects.push_back(newGameObject);
		return newGameObject;
	}
	GameObject* GameWorld::CreateGameObject(std::string name)
	{
		GameObject* newGameObject = new GameObject(name);
		gameObjects.push_back(newGameObject);
		return newGameObject;
	}
	void GameWorld::DestroyGameObject(GameObject* gameObject)
	{
		markedToDestroyGameObjects.push_back(gameObject);
	}
	void GameWorld::Clear()
	{
		for (int i = gameObjects.size() - 1; i >= 0; i--)
		{
			if (gameObjects[i] == nullptr)
			{
				continue;
			}

			if (gameObjects[i]->GetComponent<TransformComponent>()->GetParent() == nullptr)
			{
				DestroyGameObjectImmediate(gameObjects[i]);
			}
		}

		fixedCounter = 0.f;
	}

	void GameWorld::Print() const
	{
		for (auto& obj : gameObjects)
		{
			if (obj == nullptr)
			{
				continue;
			}
			if (obj->GetComponent<TransformComponent>()->GetParent() == nullptr)
			{
				obj->Print();
			}
		}
	}

	const std::vector<GameObject*>& GameWorld::GetGameObjects() const
	{
		return gameObjects;
	}

	GameObject* GameWorld::FindGameObject(const std::string& name) const
	{
		for (GameObject* gameObject : gameObjects)
		{
			if (gameObject != nullptr && gameObject->GetName() == name)
			{
				return gameObject;
			}
		}

		return nullptr;
	}

	void GameWorld::EnqueueAction(std::function<void()> action)
	{
		if (!action)
		{
			return;
		}
		deferredActions.push_back(std::move(action));
	}

	void GameWorld::DestroyGameObjectImmediate(GameObject* gameObject)
	{
		auto parent = gameObject->GetComponent<TransformComponent>()->GetParent();
		if (parent != nullptr)
		{
			parent->GetGameObject()->RemoveChild(gameObject);
		}

		for (auto transform : gameObject->GetComponentsInChildren<TransformComponent>())
		{
			GameObject* gameObjectToDelete = transform->GetGameObject();

			gameObjects.erase(
			    std::remove_if(gameObjects.begin(), gameObjects.end(), [gameObjectToDelete](GameObject* obj) { return obj == gameObjectToDelete; }),
			    gameObjects.end());
			markedToDestroyGameObjects.erase(std::remove_if(markedToDestroyGameObjects.begin(), markedToDestroyGameObjects.end(),
			                                                [gameObjectToDelete](GameObject* obj) { return obj == gameObjectToDelete; }),
			                                 markedToDestroyGameObjects.end());

			delete gameObjectToDelete;
		}
	}
	void GameWorld::ExecuteDeferredActions()
	{
		auto actions = std::move(deferredActions);
		deferredActions.clear();

		for (const auto& action : actions)
		{
			action();
		}
	}
}