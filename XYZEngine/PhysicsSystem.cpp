#include "pch.h"
#include "PhysicsSystem.h"
#include "Component.h"

namespace XYZEngine
{
	PhysicsSystem* PhysicsSystem::Instance()
	{
		static PhysicsSystem physicsSystem;
		return &physicsSystem;
	}

	float PhysicsSystem::GetFixedDeltaTime() const
	{
		return fixedDeltaTime;
	}

	void PhysicsSystem::Update()
	{
		// Перед обработкой столкновений обновляем границы всех активных коллайдеров,
		// Чтобы они соответсвовали текущим позициям объектов. Использование
		// Устаревших границ может приводить к дрожангию и некорректному разрешению столкновений
		for (auto collider : colliders)
		{
			if (collider != nullptr && collider->IsEnabled())
			{
				collider->RefreshBounds();
			}
		}

		// Перебирвем все коллайдеры, которые могут учавствовать в столкновениях
		for (int i = 0; i < colliders.size(); i++)
		{
			if (!colliders[i]->IsEnabled()) // Отключенные коллайдеры не проверяем
			{
				continue;
			}

			auto body = colliders[i]->GetGameObject()->GetComponent<RigidbodyComponent>();
			// Кинематические объекты не перемещаются при разрешении столкновений.
			// Стены не должны сдвигаться игроком.
			if (body == nullptr || body->GetKinematic())
			{
				continue;
			}

			// Проверяем текущий коллайдер на пересечение с остальными
			for (int j = 0; j < colliders.size(); j++)
			{
				if (j == i) // Исключаем проверку столкновения объекта с самим собой
				{
					continue;
				}

				if (!colliders[j]->IsEnabled()) // Игнорим отключенные коллайдеры
				{
					continue;
				}

				// Проверяем пересечение прямоугольных границ двух коллайдеров.
				// В intersection сохраняем прямоугольную область их пересечения
				sf::FloatRect intersection;
				if (colliders[i]->bounds.intersects(colliders[j]->bounds, intersection))
				{
					if (colliders[i]->isTrigger != colliders[j]->isTrigger)
					{
						if (triggersEnteredPair.find(colliders[i]) == triggersEnteredPair.end() &&
						    triggersEnteredPair.find(colliders[j]) == triggersEnteredPair.end())
						{
							Trigger trigger(colliders[i], colliders[j]);
							colliders[i]->OnTriggerEnter(trigger);
							colliders[j]->OnTriggerEnter(trigger);

							triggersEnteredPair.emplace(colliders[i], colliders[j]);
						}
					}

					// Если оба коллайдера являются физическими орбъектами, устраняем их взаимное проникновение
					else if (!colliders[i]->isTrigger)
					{
						// Размеры области пересечения по X и Y
						float intersectionWidth = intersection.width;
						float intersectionHeight = intersection.height;

						// Вычисляем центра коллайдером, прибавляя половину ширины и высоты
						// к координатам верхних левых углов. Сравнение центров позволяет
						// опрределить направление, в котором необходимо переместить первый объект
						Vector2Df aCenter = {colliders[i]->bounds.left + colliders[i]->bounds.width * 0.5f,
						                     colliders[i]->bounds.top + colliders[i]->bounds.height * 0.5f};
						auto aTransform = colliders[i]->GetGameObject()->GetComponent<TransformComponent>();

						Vector2Df bCenter = {colliders[j]->bounds.left + colliders[j]->bounds.width * 0.5f,
						                     colliders[j]->bounds.top + colliders[j]->bounds.height * 0.5f};

						// Разрешаем столкновение по оси с наименьшей глубиной пересечения
						// Чтобы минимизировать смещение объекта
						if (intersectionWidth > intersectionHeight)
						{
							// Пересечение по Y меньше, поэтому смещаем объект по оси Y
							if (bCenter.y > aCenter.y)
							{
								// Второй коллайдер находится со стороны положительной оси Y
								// Смещаем первый объект в противоположную сторону
								aTransform->MoveBy({0, -intersectionHeight});
							}
							else
							{
								aTransform->MoveBy({0, intersectionHeight});
							}
						}
						else
						{
							// Пересечение по X меньше или равно пересечению по Y. Разрешаем столкновение
							// По оси X
							if (bCenter.x > aCenter.x)
							{
								aTransform->MoveBy({-intersectionWidth, 0.f}); // Второй коллайдер находится справа. Смещаем первый объект влево
							}
							else
							{
								aTransform->MoveBy({intersectionWidth, 0.f}); // Второй коллайдер находится слева. Смещаем первый объект вправо
							}
						}

						// После коррекции позиции сразу обновляем границы коллайдера
						// Последующие проверки столкновений должны использовать уже
						// Исправленную позицию объекта в текущем кадре.
						colliders[i]->RefreshBounds();

						Collision collision(colliders[i], colliders[j], intersection);
						colliders[i]->OnCollision(collision);
						colliders[j]->OnCollision(collision);
					}
				}
			}
		}

		for (auto triggeredPair = triggersEnteredPair.cbegin(), nextTriggeredPair = triggeredPair; triggeredPair != triggersEnteredPair.cend();
		     triggeredPair = nextTriggeredPair)
		{
			++nextTriggeredPair;
			if (!triggeredPair->first->bounds.intersects(triggeredPair->second->bounds))
			{
				Trigger trigger(triggeredPair->first, triggeredPair->second);
				triggeredPair->first->OnTriggerExit(trigger);
				triggeredPair->second->OnTriggerExit(trigger);

				triggersEnteredPair.erase(triggeredPair);
			}
		}
	}

	void PhysicsSystem::Subscribe(ColliderComponent* collider)
	{
		std::cout << "Subscribe " << collider << std::endl;
		colliders.push_back(collider);
	}

	void PhysicsSystem::Unsubscribe(ColliderComponent* collider)
	{
		std::cout << "Unsubscribe " << collider << std::endl;

		colliders.erase(std::remove_if(colliders.begin(), colliders.end(), [collider](ColliderComponent* obj) { return obj == collider; }), colliders.end());

		auto it = triggersEnteredPair.begin();
		while (it != triggersEnteredPair.end())
		{
			if (it->first == collider || it->second == collider)
			{
				it = triggersEnteredPair.erase(it);
			}
			else
			{
				++it;
			}
		}
	}
}