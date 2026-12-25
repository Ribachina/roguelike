#include "pch.h"
#include "GameWorld.h"
#include <utility>
#include <algorithm>
#include "Logger.h"
#include "RenderLayer.h"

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
		const RenderLayer layers[] = {RenderLayer::Environment, RenderLayer::Items, RenderLayer::EquippedWeapons, RenderLayer::Characters, RenderLayer::UI};

		for (auto layer : layers) // Перебираем слои отрисовки
		{
			for (auto object : gameObjects) // Перебираем объекты мира
			{
				if (object == nullptr || object->GetRenderLayer() != layer) // Пропускаем объекты, которых нет и которые принадлежат другому слою
				{
					continue;
				}

				object->Render(); // Отрисовываем объекты текущего слоя
			}
		}

		ExecuteDeferredActions(); // Выполняем отложенные действия после завершения удаления объектов
	}

	void GameWorld::LateUpdate()
	{
		while (!markedToDestroyGameObjects.empty())
		{
			auto gameObject = markedToDestroyGameObjects.back();
			markedToDestroyGameObjects.pop_back();

			auto objectIt = std::find(gameObjects.begin(), gameObjects.end(), gameObject); // Проверяем существует ли объект в игре
			if (objectIt != gameObjects.end())
			{
				DestroyGameObjectImmediate(gameObject);
			}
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

		if (gameObject == nullptr)
		{
			return;
		}

		auto objectIt = std::find(gameObjects.begin(), gameObjects.end(), gameObject); // итератор в контейнере игровых объектов
		if (objectIt == gameObjects.end())
		{
			return;
		}

		auto pendingIt = std::find(markedToDestroyGameObjects.begin(), markedToDestroyGameObjects.end(), gameObject); // итератор в очереди объектов на удаление
		if (pendingIt != markedToDestroyGameObjects.end())
		{
			return;
		}

		markedToDestroyGameObjects.push_back(gameObject);
	}

	void GameWorld::Clear()
	{
		while (!gameObjects.empty())
		{
			auto gameObject = gameObjects.back();
			if (gameObject == nullptr)
			{
				gameObjects.pop_back();
				continue;
			}

			const auto previousSize = gameObjects.size();
			DestroyGameObjectImmediate(gameObject);
			if (previousSize == gameObjects.size()) // Защита от бесконечного цикла
			{
				LOG_ERROR("Failed to destroy game object");
				break;
			}
		}

		markedToDestroyGameObjects.clear();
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
		if (gameObject == nullptr)
		{
			return;
		}

		auto objectIt = std::find(gameObjects.begin(), gameObjects.end(), gameObject);
		if (objectIt == gameObjects.end())
		{
			return;
		}

		auto transform = gameObject->GetComponent<TransformComponent>();
		if (transform == nullptr)
		{
			return;
		}

		auto parent = transform->GetParent();
		if (parent != nullptr)
		{
			parent->GetGameObject()->RemoveChild(gameObject);
		}

		for (auto childTransform : gameObject->GetComponentsInChildren<TransformComponent>())
		{
			GameObject* gameObjectToDelete = childTransform->GetGameObject();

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