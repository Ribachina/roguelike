#pragma once

namespace XYZEngine
{
	class GameObject;

	class Component
	{
	  public:
		Component(GameObject* gameObject);
		virtual ~Component();

		virtual void Update(float deltaTime) = 0;
		virtual void Render() = 0;

		void SetEnabled(bool newEnabled);
		bool IsEnabled() const;

		GameObject* GetGameObject();

	  protected:
		GameObject* gameObject;

	  private:
		bool enabled = true;
	};
} // namespace XYZEngine