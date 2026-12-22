#pragma once
#include "Component.h"
#include <map>
#include "AnimationClip.h"
#include <string>

namespace XYZEngine
{

	class SpriteRendererComponent;

	// Универсальный компонент воспроизведения спрайтовых анимаций
	class AnimationComponent : public Component
	{
	  public:
		AnimationComponent(GameObject* gameObject);

		void Update(float deltaTime) override;
		void Render() override;

		void AddAnimation(const std::string& name, const AnimationClip& clip); // Регистрируем уникальный анимационный клип под именем
		void Play(const std::string& name);                                    // Запуск анимации с первого кадра. Повторный вызов не сбрасывает прогресс
		void Stop();                                                           // Останавливает воспроизведение, сохраняя текущий кадр

		bool IsPlaying() const;  // Вовзращает true, если анимация уже идёт
		bool IsFinished() const; // Возвращает true, если "одноразовая" анимация завершилась

		float GetProgress() const; // Возвращает прогресс анимации от 0 до 1

	  private:
		SpriteRendererComponent* renderer = nullptr;     // Компонент, который отвечает за отображение текущего кадра
		std::map<std::string, AnimationClip> animations; // Зарегестрированные анимации игрового объекта
		std::string currentAnimationName = "";           // Имя выбранной анимации
		int currentFrame = 0;                            // Индекс текущего кадра
		float frameTimer = 0.f;                          // Накопленное время воспроизведения текущего кадра
		bool isPlaying = false;                          // Активно ли воспроизведение анимации
		bool isFinished = false;                         // Завершилась ли "одноразовая" анимация

		void ApplyCurrentFrame(); // Получает текстуру текущего кадра из ResourceSystem и передаёт в SpriteRendererComponent
	};
}
