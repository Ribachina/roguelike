#pragma once
#include "Component.h"
#include <map>
#include "AnimationClip.h"
#include <string>

namespace XYZEngine
{
	
	class SpriteRendererComponent;
	
	class AnimationComponent : public Component
	{
	  public:
		AnimationComponent(GameObject* gameObject);

		void Update(float deltaTime) override;
		void Render() override;

		void AddAnimation(const std::string& name, const AnimationClip& clip);
		void Play(const std::string& name);
		void Stop();
		
		bool IsPlaying() const;
		bool IsFinished() const;
	
	
	  private:
		SpriteRendererComponent* renderer = nullptr;
		std::map<std::string, AnimationClip> animations;
		std::string currentAnimationName = "";
		int currentFrame = 0;
		float frameTimer = 0.f;
		bool isPlaying = false;
		bool isFinished = false;

		void ApplyCurrentFrame();
	};
} // namespace XYZEngine
