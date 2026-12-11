#include "pch.h"
#include "AnimationComponent.h"
#include "SpriteRendererComponent.h"
#include "GameObject.h"
#include "Logger.h"
#include "ResourceSystem.h"

namespace XYZEngine
{
	AnimationComponent::AnimationComponent(GameObject* gameObject)
		: Component(gameObject)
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

		while (frameTimer >= clip.frameDuration)
		{
			frameTimer -= clip.frameDuration;
			currentFrame++;
			if (currentFrame >= clip.frameCount)
			{
				if (clip.loop == true)
				{
					currentFrame = 0;
				}
				else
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

	void AnimationComponent::AddAnimation(const std::string& name, const AnimationClip& clip)
	{
		if (name.empty() || clip.textureMapName.empty() || clip.frameCount <= 0 || clip.frameDuration <= 0.f)
		{
			LOG_WARNING("Invalid animation parameters: " + name);
			return;
		}
		if (animations.find(name) != animations.end())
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

		const auto& clip = animation->second;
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

		ApplyCurrentFrame();
	}

	void AnimationComponent::Stop()
	{
		frameTimer = 0.f;
		isPlaying = false;
		isFinished = false;
	}
}
