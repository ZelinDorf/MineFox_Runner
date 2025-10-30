#include "pch.h"
#include "GameManager.h"

#include "Entity.h"
#include "Character.h"
#include "Collider.h"
#include "PhysicManager.h"

#include "RunnerCamera.h"
#include "ChunkManager.h"
#include "InvisibleWall.h"
#include "Controller.h"

GameManager* GameManager::m_pInstance = nullptr;

GameManager* GameManager::GetInstance()
{
	if (m_pInstance == nullptr)
	{
		m_pInstance = new GameManager();
	}

	return m_pInstance;
}

int GameManager::GenerateRandomNumber(int min, int max)
{
	int range = max - min + 1;

	int value = rand() % range + min;

	return value;
}

void GameManager::PlayerFall()
{
	m_pPlayer->Fall();
}

void GameManager::InitGame()
{
	mLastTime = std::chrono::high_resolution_clock::now();

	m_pWindow = new Window(L"Runner", 1920, 1080);

	m_pCamera = new RunnerCamera();

	m_pPlayer = new Character();	
	m_pCamera->SetPlayer(m_pPlayer);

	m_pPlayer->Init();
	m_vEntity.push_back(m_pPlayer);

	m_pChunkManager = new ChunkManager();
	m_pChunkManager->Init();
	m_pChunkManager->SetWindow(m_pWindow);

	m_pController = new Controller;

	//SkyBox
	{
		std::vector<gce::Vector3f32> allPos = {
				{ -100.0f, 0.0f, 100.0f },//left

				{ 0.0f, 100.0f, 100.0f },//top

				{ 0.0f, 0.0f, 200.0f },//front

				{ 0.0f, -100.0f, 100.0f },//bottom

				{ 100.0f, 0.0f, 100.0f }//right
		};

		std::vector<gce::Vector3f32> allRotation = {
				{ -90.0f, -90.0f, 0.0f },//left

				{ 180.0f, 0.0f, 0.0f },//top

				{ -90.0f, 0.0f, 0.0f },//front

				{ 0.0f, 0.0f, 0.0f },//bottom

				{ -90.0f, 90.0, 0.0f }//right
		};

		std::vector<const char*> allTexture = {
			"res/Textures/cubeMap/skyBox_Left.png",

			"res/Textures/cubeMap/skyBox_Top.png",

			"res/Textures/cubeMap/skyBox_Front.png",

			"res/Textures/cubeMap/skyBox_Bottom.png",

			"res/Textures/cubeMap/skyBox_Right.png"

		};

		gce::Vector3f32 allScale({ 200.0f, 1.0f, 200.0f });

		for (int i = 0; i < allPos.size(); i++)
		{
			Texture* texture = AssetManager::GetInstance()->GetTexture(allTexture[i]);

			Plane* newSkyPlane = new Plane();
			newSkyPlane->SetPosition(allPos[i]);
			newSkyPlane->SetScale(allScale);
			newSkyPlane->SetRotation(allRotation[i]);
			newSkyPlane->SetColor({ 1.0f,1.0f,1.0f });
			newSkyPlane->SetTexture(*texture);

			m_vSky.push_back(newSkyPlane);
		}

	}

	Light light = Light::CreatePointLight({0.0f, 125.0f, 125.0f}, {1.0f, 0.9f, 0.9f, 1.0f}, 1000.0f, 75.0f, 10.0f);
	Light::AddLight(light);

	//Text
	mTextScore = new Text;
}

void GameManager::RunGame()
{
	while (m_pWindow->IsOpen())
	{
		m_pWindow->Begin(*m_pCamera->GetCamera());

		Draw();

		m_pWindow->End();
		m_pWindow->Display();

		//Game Logic
		Update();
	}
}

void GameManager::Pause()
{
	mIsPaused = !mIsPaused;
}

void GameManager::Draw()
{
	for (Entity* entity : m_vEntity)
	{
		m_pWindow->Draw(*entity->GetGeo());
	}

	m_pChunkManager->Draw();

	for (Plane* sky : m_vSky)
	{
		m_pWindow->Draw(*sky);
	}

	m_pWindow->DrawText(*mTextScore);
}

void GameManager::Update()
{
	//DeltaTime
	std::chrono::steady_clock::time_point currentTime = std::chrono::high_resolution_clock::now();
	
	std::chrono::duration<float> delta = currentTime - mLastTime;
	mDeltaTime = delta.count();

	mLastTime = currentTime;

	mTime += mDeltaTime;
	m_pController->Update();

	if (mIsPaused == false)
	{
		//Update entities
		for (int i = 0; i < m_vEntity.size(); i++)
		{
			m_vEntity[i]->Update();
		}

		m_pPhysicManager->CheckCollision(m_vCollider);

		m_pChunkManager->Update(mDeltaTime);

		//Sky
		/*gce::Vector3f32 cameraPos = m_pCamera->GetCamera()->GetPosition();
		mSky->SetPosition({ cameraPos.x , cameraPos.y - 50.0f, 100.0f});*/

		//Text
		mTextScore->SetText(std::to_wstring(mScore));
	}
}

void GameManager::Restart()
{
	m_pPlayer->Reset();
	m_pChunkManager->Reset();

	for (Entity* entity : m_vEntity)
	{
		if (entity->IsName("Bullet"))
			entity->Destroy();

		else if (entity->IsName("Destructible"))
			entity->Destroy();
	}

	mScore = 0;
}

void GameManager::AddEntity(Entity* entity)
{
	m_vEntity.push_back(entity);
}

void GameManager::RemoveEntity(Entity* entity)
{
	bool found = false;

	int i = 0;

	while (found == false && i < m_vEntity.size())
	{
		if (m_vEntity[i] == entity)
		{
			found = true;
			m_vEntity.erase(m_vEntity.begin() + i);
		}

		i++;
	}
}

void GameManager::AddCollider(Collider* entity)
{
	m_vCollider.push_back(entity);
}

void GameManager::RemoveCollider(Collider* entity)
{
	bool found = false;

	int i = 0;

	while (found == false && i < m_vCollider.size())
	{
		if (m_vCollider[i] == entity)
		{
			found = true;
			m_vCollider.erase(m_vCollider.begin() + i);
		}

		i++;
	}
}
