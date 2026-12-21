#pragma once

#include "GameObject.h"
#include "PhysicsSystem.h"
#include <vector>

namespace XYZEngine
{
	class GameWorld
	{
	  public:
		static GameWorld* Instance();

		void Update(float deltaTime);
		void FixedUpdate(float deltaTime);
		void Render();
		void LateUpdate();

		GameObject* CreateGameObject();
		GameObject* CreateGameObject(std::string name);
		void DestroyGameObject(GameObject* gameObject);
		void Clear();

		void Print() const;

		const std::vector<GameObject*>& GetGameObjects() const; // Возвращает списое объектов игрового мира

		GameObject* FindGameObject(const std::string& name) const; // Метод ищет объекты в игре по имени

		void EnqueueAction(std::function<void()> action);

	  private:
		GameWorld()
		{
		}
		~GameWorld()
		{
		}

		GameWorld(GameWorld const&) = delete;
		GameWorld& operator=(GameWorld const&) = delete;

		float fixedCounter = 0.f;

		std::vector<GameObject*> gameObjects = {};
		std::vector<GameObject*> markedToDestroyGameObjects = {};

		void DestroyGameObjectImmediate(GameObject* gameObject);

		std::vector<std::function<void()>> deferredActions; // Действия, которые ожидают выполнения после обновления игровых объектов
		void ExecuteDeferredActions();                      // Выполняет накопленные отложенные действия
	};
}