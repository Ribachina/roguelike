#include "Floor.h"
#include "GameWorld.h"
#include "GameObject.h"
#include "TransformComponent.h"
#include "SpriteRendererComponent.h"
#include "ResourceSystem.h"
#include "RenderLayer.h"

namespace XYZRoguelike
{
	Floor::Floor(float x, float y, float width, float height)
	{
		gameObject = XYZEngine::GameWorld::Instance()->CreateGameObject("Floor");
		gameObject->SetRenderLayer(XYZEngine::RenderLayer::Environment);

		auto renderer = gameObject->AddComponent<XYZEngine::SpriteRendererComponent>();
		renderer->SetTexture(*XYZEngine::ResourceSystem::Instance()->GetTextureShared("floor"));
		renderer->SetPixelSize(static_cast<int>(width), static_cast<int>(height));

		auto transform = gameObject->GetComponent<XYZEngine::TransformComponent>();
		transform->SetWorldPosition(x, y);
	}

	XYZEngine::GameObject* Floor::GetGameObject()
	{
		return gameObject;
	}
}
