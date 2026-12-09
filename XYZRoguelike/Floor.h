#pragma once

namespace XYZEngine
{
	class GameObject;
}

namespace XYZRoguelike
{
	class Floor
	{
	  public:
		Floor(float x, float y, float width, float height);

		XYZEngine::GameObject* GetGameObject();

	  private:
		XYZEngine::GameObject* gameObject = nullptr;
	};
} // namespace XYZRoguelike
