#include "pch.h"
#include "S_Chunk.h"
#include "InvisibleWall.h"

#include "GameManager.h"

#include "Crystal.h"

void S_Chunk::Create(gce::Vector3f32 enterPointPos)
{
	//floor
	{
		std::vector<gce::Vector3f32> allPos = {
			{ -5.0f, 0.0f, 2.5f },
			{ 0.0f, 0.0f, 2.5f },
			{ 5.0f, 0.0f, 2.5f },

			{ 3.75f, 0.0f, 8.75f },
			{ 3.75f, 0.0f, 16.25f },

			{ -3.75f, 0.0f, 18.75f },
			{ -3.75f, 0.0f, 26.25f },

			{ -5.0f, 0.0f, 32.5f },
			{ 0.0f, 0.0f, 32.5f },
			{ 5.0f, 0.0f, 32.5f }
		};

		std::vector<gce::Vector3f32> allScale = {
			{ 5.0f, 1.0f, 5.0f },
			{ 5.0f, 1.0f, 5.0f },
			{ 5.0f, 1.0f, 5.0f },

			{ 7.5f, 1.0f, 7.5f },
			{ 7.5f, 1.0f, 7.5f },

			{ 7.5f, 1.0f, 7.5f },
			{ 7.5f, 1.0f, 7.5f },

			{ 5.0f, 1.0f, 5.0f },
			{ 5.0f, 1.0f, 5.0f },
			{ 5.0f, 1.0f, 5.0f }
		};

		Texture* ice = AssetManager::GetInstance()->GetTexture("res/Textures/ice.png");

		for (int i = 0; i < allPos.size(); i++)
		{
			Geometry* newFloor = new Cube();
			gce::Vector3f32 newFloorPos = allPos[i];
			newFloor->SetPosition(newFloorPos + enterPointPos);
			newFloor->SetScale(allScale[i]);
			newFloor->SetColor({ 0.208f, 0.922f, 0.906f });
			newFloor->SetTexture(*ice);
			m_vGeometries.push_back(newFloor);
		}

		mExitPoint = enterPointPos + allPos[0] + allPos[allPos.size() - 1];
	}

	//InvisibleWalls
	{
		gce::Vector3f32 frontWallPos = { -3.75f, 0.0f, 10.0f };
		InvisibleWall* frontWall = new InvisibleWall({ frontWallPos + enterPointPos });
		frontWall->SetScale({ 7.5f, 7.5f, 7.5f });
		frontWall->SetRayon(3.75f);
		frontWall->SetOffset({ 0.0f, -1.5f, 0.0f });
		m_vWalls.push_back(frontWall);

		gce::Vector3f32 backWallPos = { 3.75f, 0.0f, 25.0f };
		InvisibleWall* backWall = new InvisibleWall({ backWallPos + enterPointPos });
		backWall->SetScale({ 7.5f, 7.5f, 7.5f });
		backWall->SetRayon(3.75f);
		backWall->SetOffset({ 0.0f, -1.5f, 0.0f });
		m_vWalls.push_back(backWall);

		//debug
		GameManager* gm = GameManager::GetInstance();
	}

	//Obstacls
	Crystal* crystal = new Crystal;
	crystal->Init();
	gce::Vector3f32 crystalPos = { -6.5f, 2.0f, 13.5f };
	crystal->SetPosition(crystalPos + enterPointPos);
	m_vObstacles.push_back(crystal);
}
