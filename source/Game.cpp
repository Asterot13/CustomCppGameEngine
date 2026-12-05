#include "Game.h"
#include "BaseObjects/TestObject.h"
#include "BaseObjects/Player.h"
#include "BaseObjects/JumpPlatform.h"
#include "BaseObjects/Bullet.h"
#include <iostream>
#include "GLFW/glfw3.h"

void Game::RegisterTypes()
{
	Player::Register();
	JumpPlatform::Register();
	Bullet::Register();
}

bool Game::Init()
{
#if 0
	// Build scene throw the objects
	m_scene = new eng::Scene();
	eng::Engine::GetInstance().SetScene(m_scene);
	auto& fileSystem = eng::Engine::GetInstance().GetFileSystem();
	
	auto texture = eng::Texture::LoadFromFile("brick.png");
	
	auto player = m_scene->CreateGameObject<Player>("Player");
	player->Init();
	m_scene->SetMainCamera(player);
	
	m_scene->CreateGameObject<TestObject>("TestObject");
	
    auto material = eng::Material::Load("materials/brick.mat");
	auto mesh = eng::Mesh::CreateBox();
	
	auto GameObjectA = m_scene->CreateGameObject("Object A");
	GameObjectA->AddComponent(new eng::MeshComponent(mesh, material));
	GameObjectA->SetPosition(glm::vec3(0.0f, 3.0f, 0.0f));
	
	auto GameObjectB = m_scene->CreateGameObject("Object B");
	GameObjectB->AddComponent(new eng::MeshComponent(mesh, material));
	GameObjectB->SetPosition(glm::vec3(0.0f, 2.0f, 3.0f));
	GameObjectB->SetRotation(glm::vec3(0.0f, 2.0f, 0.0f));
	
	auto GameObjectC = m_scene->CreateGameObject("Object C");
	GameObjectC->AddComponent(new eng::MeshComponent(mesh, material));
	GameObjectC->SetPosition(glm::vec3(-2.0f, 0.0f, 0.0f));
	GameObjectC->SetRotation(glm::vec3(1.0f, 0.0f, 1.0f));
	GameObjectC->SetScale(glm::vec3(1.5f, 1.5f, 1.5f));
	
	auto SuzanneGameObject = eng::GameObject::LoadGLTF("models/Suzanne/Suzanne.gltf");
	SuzanneGameObject->SetPosition(glm::vec3(0.0f, 0.0f, -5.0f));
	
	auto Light = m_scene->CreateGameObject("Light");
	auto LightComponent = new eng::LightComponent();
	LightComponent->SetColor(glm::vec3(1.0f));
	Light->AddComponent(LightComponent);
	Light->SetPosition(glm::vec3(0.0f, 5.0f, 0.0f));
	
	auto ground = m_scene->CreateGameObject("Ground");
	ground->SetPosition(glm::vec3(0.0f, -5.0f, 0.0f));
	
	glm::vec3 groundExtents = glm::vec3(20.0f, 2.0f, 20.0f);
	auto groundMesh = eng::Mesh::CreateBox(groundExtents);
	ground->AddComponent(new eng::MeshComponent(groundMesh, material));
	
	auto groundCollider = std::make_shared<eng::BoxCollider>(groundExtents);
	auto groundBody = std::make_shared<eng::RigidBody>(eng::RigidBodyType::Static, groundCollider, 0.0f, 0.5f);
	ground->AddComponent(new eng::PhysicsComponent(groundBody));
	
	auto boxObject = m_scene->CreateGameObject("FallingBox");
	boxObject->AddComponent(new eng::MeshComponent(mesh, material));
	boxObject->SetPosition(glm::vec3(0.0f, 5.0f, -5.0f));
	boxObject->SetRotation(glm::quat(0.0f, 1.0f, 0.0f, 1.57f));
	auto boxCollider = std::make_shared<eng::BoxCollider>(glm::vec3(1.0f));
	auto boxBody = std::make_shared<eng::RigidBody>(eng::RigidBodyType::Dynamic, boxCollider, 5.0f, 0.5f);
	boxObject->AddComponent(new eng::PhysicsComponent(boxBody));
#endif
	
	// 3D scene
	auto scene = eng::Scene::Load("scenes/TestLevel.sc");
	m_scene = scene;
	auto& engine = eng::Engine::GetInstance();
	engine.SetScene(m_scene);
	
	m_3DRootObject = m_scene->FindObjectByName("3DRoot");
	if (m_3DRootObject)
	{
		m_3DRootObject->SetActive(false);
	}
	
	auto* canvasComponent = engine.GetUIInputSystem().GetCanvas();
	if (!canvasComponent)
	{
		return false;
	}
	
	canvasComponent->SetActive(true);
	engine.SetCursorEnabled(true);
	engine.GetUIInputSystem().SetActive(true);
	
	if (auto* button = canvasComponent->GetOwner()->FindChildByName("PlayButton"))
	{
		if (auto* buttonComponent = button->GetComponent<eng::ButtonComponent>())
		{
			buttonComponent->onClick = [&engine, this]
			{
				engine.GetUIInputSystem().SetActive(false);
				engine.GetUIInputSystem().GetCanvas()->SetActive(false);
				engine.SetCursorEnabled(false);
				
				if (m_3DRootObject)
				{
					m_3DRootObject->SetActive(true);
				}
			};
		}
	}
	
	if (auto* button = canvasComponent->GetOwner()->FindChildByName("ExitButton"))
	{
		if (auto* buttonComponent = button->GetComponent<eng::ButtonComponent>())
		{
			buttonComponent->onClick = [&engine, this]
			{
				SetNeedsToBeClosed(true);
			};
		}
	}
	
	engine.GetGraphicsAPI().SetClearColor(
		117.0f / 256.0f,
		187.0f / 256.0f,
		253.0f / 256.0f,
		1.0f
	);
	
#if 0
	// 2D scene
	m_scene = std::make_shared<eng::Scene>();
	eng::Engine::GetInstance().SetScene(m_scene);
	
	auto Sprite = m_scene->CreateGameObject("Sprite");
	
	auto SpriteComponent = new eng::SpriteComponent();
	auto texture = eng::Texture::LoadFromFile("textures/brick.png");
	SpriteComponent->SetTexture(texture);
	SpriteComponent->SetSize(glm::vec2(200.0f, 100.0f));
	SpriteComponent->SetUpperRightUV(glm::vec2(2.0f, 1.0f));
	
	Sprite->AddComponent(SpriteComponent);
	Sprite->SetPosition2D(glm::vec2(500.0f, 500.0f));
	Sprite->SetRotation2D(glm::radians(45.0f));
	
	auto Camera = m_scene->CreateGameObject("Camera");
	auto CameraComponent = new eng::CameraComponent();
	Camera->AddComponent(CameraComponent);
	m_scene->SetMainCamera(Camera);
	
	auto Canvas = m_scene->CreateGameObject("Canvas");
	auto CanvasComponent = new eng::CanvasComponent();
	Canvas->AddComponent(CanvasComponent);
	
	auto& uiInput = eng::Engine::GetInstance().GetUIInputSystem();
	uiInput.SetActive(true);
	uiInput.SetCanvas(CanvasComponent);
	
	auto button = m_scene->CreateGameObject("Button", Canvas);
	button->SetPosition2D(glm::vec2(300.0f, 300.0f));
	auto buttonComponent = new eng::ButtonComponent();
	buttonComponent->SetRect(glm::vec2(150.0f, 50.0f));
	button->AddComponent(buttonComponent);
	
	auto text = m_scene->CreateGameObject("Text", Canvas);
	text->SetPosition2D(glm::vec2(300.0f, 300.0f));
	auto textComponent = new eng::TextComponent();
	text->AddComponent(textComponent);
	textComponent->SetText("Hello");
	textComponent->SetFont("font/arial.ttf", 24);
	textComponent->SetColor(glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
#endif
	
	return true;
}

void Game::Update(float DeltaTime)
{
	m_scene->Update(DeltaTime);
	
	auto& engine = eng::Engine::GetInstance();
	if (engine.GetInputManager().IsKeyPressed(GLFW_KEY_ESCAPE))
	{
		if (m_3DRootObject && m_3DRootObject->IsActive())
		{
			engine.GetUIInputSystem().SetActive(true);
			engine.GetUIInputSystem().GetCanvas()->SetActive(true);
			engine.SetCursorEnabled(true);
			m_3DRootObject->SetActive(false);
		}
	}
}

void Game::Destroy()
{
}
