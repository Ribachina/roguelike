#include "pch.h"
#include "AnimationComponent.h"
#include "SpriteRendererComponent.h"
#include "GameObject.h"
#include "Logger.h"
#include "ResourceSystem.h"

namespace XYZEngine
{
	AnimationComponent::AnimationComponent(GameObject* gameObject) : Component(gameObject)
	{
		renderer = gameObject->GetComponent<SpriteRendererComponent>();
	}

	void AnimationComponent::Update(float deltaTime)
	{
		if (!isPlaying)
		{
			return;
		}

		if (renderer == nullptr)
		{
			return;
		}

		auto currentAnimation = animations.find(currentAnimationName);
		if (currentAnimation == animations.end())
		{
			return;
		}

		const auto& clip = currentAnimation->second;

		frameTimer += deltaTime;

		while (frameTimer >= clip.frameDuration) // »спользуем while, чтобы при большом deltaTime можно было обработать
		                                         // сразу несколько кадров анимации
		{
			frameTimer -= clip.frameDuration; // —охран€ем остаток накопленного вроемени, чтобы анимаци€ не замедл€лась
			currentFrame++;
			if (currentFrame >= clip.frameCount)
			{
				if (clip.loop == true) // ѕри завершении зацикленной анимации, возвращаемс€ к первому кадру
				{
					currentFrame = 0;
				}
				else // "ќдноразова€" анимаци€ остаЄтс€ на последнем кадре
				{
					currentFrame = clip.frameCount - 1;
					isPlaying = false;
					isFinished = true;
					frameTimer = 0.f;
					break;
				}
			}

			ApplyCurrentFrame();
		}
	}

	void AnimationComponent::Render()
	{
	}

	bool AnimationComponent::IsPlaying() const
	{
		return isPlaying;
	}

	bool AnimationComponent::IsFinished() const
	{
		return isFinished;
	}

	float AnimationComponent::GetProgress() const
	{
		auto currentAnimationClip = animations.find(currentAnimationName);
		if (currentAnimationClip == animations.end())
		{
			return 0.0f;
		}

		if (isFinished) // ќдноразова€ анимаци€ заверешена прогресс - 100
		{
			return 1.f;
		}

		const auto& clip = currentAnimationClip->second;

		float elapsedTime = currentFrame * clip.frameDuration + frameTimer; // ¬рем€ пройденных кадров с учЄтом текущего кадра
		float totalDuration = clip.frameCount * clip.frameDuration;			// ѕолна€ продолжительность одного цикла анимации

		return elapsedTime / totalDuration;									// ¬озвращаем прошедшее врем€ в диапазон от 0 до 1
	}

	void AnimationComponent::AddAnimation(const std::string& name, const AnimationClip& clip)
	{
		if (name.empty() || clip.textureMapName.empty() || clip.frameCount <= 0 || clip.frameDuration <= 0.f) // ѕроверка корректности параметров
		{
			LOG_WARNING("Invalid animation parameters: " + name);
			return;
		}
		if (animations.find(name) != animations.end()) // Ќе допускаем повторной регистрации анимации
		{
			LOG_WARNING("Animation already exists: " + name);
			return;
		}

		animations.emplace(name, clip);
	}

	void AnimationComponent::ApplyCurrentFrame()
	{
		if (renderer == nullptr)
		{
			return;
		}

		auto animation = animations.find(currentAnimationName);
		if (animation == animations.end())
		{
			return;
		}

		const auto& clip = animation->second; // ѕолучаем отдельный кадр из зарегестрированной карты текстур
		auto texture = ResourceSystem::Instance()->GetTextureMapElementShared(clip.textureMapName, currentFrame);
		if (texture == nullptr)
		{
			return;
		}
		renderer->SetTexture(*texture);
	}

	void AnimationComponent::Play(const std::string& name)
	{
		if (renderer == nullptr)
		{
			return;
		}

		auto animation = animations.find(name);
		if (animation == animations.end())
		{
			LOG_WARNING("Invalid animation" + name);
			return;
		}

		const auto& clip = animation->second;
		auto availableFrameCount = ResourceSystem::Instance()->GetTextureMapElementsCount(clip.textureMapName);
		if (availableFrameCount < clip.frameCount)
		{
			LOG_WARNING("Not enough frames in texture map");
			return;
		}

		if (isPlaying && currentAnimationName == name)
		{
			return;
		}

		currentAnimationName = name;
		currentFrame = 0;
		frameTimer = 0.f;
		isPlaying = true;
		isFinished = false;

		ApplyCurrentFrame(); // —разу отображаем первый кадр, до Update
	}

	void AnimationComponent::Stop()
	{
		frameTimer = 0.f;
		isPlaying = false;
		isFinished = false;
	}
}
