#include "pch.h"
#include "Vector.h"
#include "GameWorld.h"
#include "TransformComponent.h"
#include "Component.h"
#include "Logger.h"

TEST(VectorTests, ZeroContructor)
{
	XYZEngine::Vector2D<float> vector;
	EXPECT_EQ(vector.x, 0);
	EXPECT_EQ(vector.y, 0);
}

TEST(VectorTests, Contructor)
{
	XYZEngine::Vector2D<float> vector(5.f, -3.f);
	EXPECT_EQ(vector.x, 5.f);
	EXPECT_EQ(vector.y, -3.f);
}

TEST(VectorTests, VectorPlusVector)
{
	XYZEngine::Vector2D<float> first(4.f, -3.f);
	XYZEngine::Vector2D<float> second(-4.f, 9.f);
	XYZEngine::Vector2D<float> third = first + second;

	EXPECT_EQ(third.x, 0);
	EXPECT_EQ(third.y, 6);
}

TEST(VectorTests, VectorMinusVector)
{
	XYZEngine::Vector2D<float> first(4.f, -3.f);
	XYZEngine::Vector2D<float> second(-4.f, 9.f);
	XYZEngine::Vector2D<float> third = first - second;

	EXPECT_EQ(third.x, 8);
	EXPECT_EQ(third.y, -12);
}

TEST(VectorTests, NegativeVector)
{
	XYZEngine::Vector2D<float> first(4.f, -3.f);
	XYZEngine::Vector2D<float> second = -first;

	EXPECT_EQ(second.x, -4);
	EXPECT_EQ(second.y, 3);
}

TEST(VectorTests, VectorMultiplyVector)
{
	XYZEngine::Vector2D<float> first(4.f, -3.f);
	XYZEngine::Vector2D<float> second(-4.f, 9.f);
	XYZEngine::Vector2D<float> third = first * second;

	EXPECT_EQ(third.x, -16);
	EXPECT_EQ(third.y, -27);
}

TEST(VectorTests, ScalarMultiplyVector)
{
	XYZEngine::Vector2D<float> first(4.f, -3.f);
	XYZEngine::Vector2D<float> second = -1.5f * first;

	EXPECT_EQ(second.x, -6);
	EXPECT_EQ(second.y, 4.5f);
}

TEST(VectorTests, VectorMultiplyScalar)
{
	XYZEngine::Vector2D<float> first(4.f, -3.f);
	XYZEngine::Vector2D<float> second = first * -1.5f;

	EXPECT_EQ(second.x, -6);
	EXPECT_EQ(second.y, 4.5f);
}

TEST(VectorTests, Equal)
{
	XYZEngine::Vector2D<float> first(4.f, -3.f);
	XYZEngine::Vector2D<float> second(4.f, -3.f);
	XYZEngine::Vector2D<float> third(4.f, -6.2f);

	EXPECT_TRUE(first == second);
	EXPECT_TRUE((first == third) == false);
}

TEST(VectorTests, NotEqual)
{
	XYZEngine::Vector2D<float> first(4.f, -3.f);
	XYZEngine::Vector2D<float> second(4.f, -3.f);
	XYZEngine::Vector2D<float> third(4.f, -6.2f);

	EXPECT_TRUE((first != second) == false);
	EXPECT_TRUE(first != third);
}

TEST(VectorTests, DotProduct)
{
	XYZEngine::Vector2D<float> first(1.f, -3.f);
	XYZEngine::Vector2D<float> second(6.f, -2.f);

	EXPECT_EQ(first.DotProduct(second), 12.f);
}

TEST(VectorTests, GetLength)
{
	XYZEngine::Vector2D<float> first(4.f, -3.f);

	EXPECT_EQ(first.GetLength(), 5.f);
}

TEST(GameWorldTests, DestroyObjectTwice)
{
	auto world = XYZEngine::GameWorld::Instance();
	world->Clear();

	auto object = world->CreateGameObject("TestObject");
	world->DestroyGameObject(object);
	world->DestroyGameObject(object);

	EXPECT_EQ(world->GetGameObjects().size(), 1u); // Объект ещё существует в игре
	world->LateUpdate();

	EXPECT_TRUE(world->GetGameObjects().empty()); // Объект удалён из игры
}

TEST(GameWorldTests, DestroyParentAndChild)
{
	auto world = XYZEngine::GameWorld::Instance();
	world->Clear();

	auto parent = world->CreateGameObject("Parent");
	auto child = world->CreateGameObject("Child");

	auto parentTransform = parent->GetComponent<XYZEngine::TransformComponent>();
	auto childTransform = child->GetComponent<XYZEngine::TransformComponent>();

	ASSERT_NE(parentTransform, nullptr);
	ASSERT_NE(childTransform, nullptr);

	childTransform->SetParent(parentTransform);
	world->DestroyGameObject(child);
	world->DestroyGameObject(parent);

	EXPECT_EQ(world->GetGameObjects().size(), 2u);
	world->LateUpdate();

	EXPECT_TRUE(world->GetGameObjects().empty());
}

TEST(GameWorldTests, DestroyNullObject)
{
	auto world = XYZEngine::GameWorld::Instance();
	world->Clear();

	auto object = world->CreateGameObject("Object");
	world->DestroyGameObject(nullptr);
	world->LateUpdate();
	EXPECT_EQ(world->GetGameObjects().size(), 1u);

	world->Clear();
}

TEST(GameWorldTests, CannotRemoveTransform)
{
	XYZEngine::SetupLogger();

	auto world = XYZEngine::GameWorld::Instance();
	world->Clear();

	auto object = world->CreateGameObject("Object");
	auto objectTransform = object->GetComponent<XYZEngine::TransformComponent>();
	ASSERT_NE(objectTransform, nullptr);

	object->RemoveComponent(objectTransform);
	auto remainingTransform = object->GetComponent<XYZEngine::TransformComponent>();
	EXPECT_EQ(objectTransform, remainingTransform);

	world->Clear();
}

TEST(GameWorldTests, ClearWorld)
{
	auto world = XYZEngine::GameWorld::Instance();
	world->Clear();

	auto firstChild = world->CreateGameObject("Son");
	auto secondChild = world->CreateGameObject("SecondSon");
	auto parent = world->CreateGameObject("Parent");

	auto firstChildTransform = firstChild->GetComponent<XYZEngine::TransformComponent>();
	auto secondChildTransform = secondChild->GetComponent<XYZEngine::TransformComponent>();
	auto parentTransform = parent->GetComponent<XYZEngine::TransformComponent>();

	ASSERT_NE(firstChildTransform, nullptr);
	ASSERT_NE(secondChildTransform, nullptr);
	ASSERT_NE(parentTransform, nullptr);

	firstChildTransform->SetParent(parentTransform);
	secondChildTransform->SetParent(parentTransform);

	auto object = world->CreateGameObject("Object");

	EXPECT_EQ(world->GetGameObjects().size(), 4u);

	world->DestroyGameObject(firstChild);
	world->Clear();

	EXPECT_TRUE(world->GetGameObjects().empty());
	world->LateUpdate();
	EXPECT_TRUE(world->GetGameObjects().empty());
}
