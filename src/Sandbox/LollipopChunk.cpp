#include "pch.h"
#include "LollipopChunk.h"
#include "InvisibleWall.h"

#include "Box.h"
#include "Spike.h"
#include "Wall.h"

void LollipopChunk::Create(gce::Vector3f32 enterPointPos)
{
	//floor
	{
		std::vector<gce::Vector3f32> allPos = {
			{ 0.0f, 0.0f, 2.5f },
			{ 0.0f, 0.0f, 7.5f },

			{ -5.0f, 0.0f, 12.5f },
			{ 0.0f, 0.0f, 12.5f },
			{ 5.0f, 0.0f, 12.5f },

			{ -5.0f, 0.0f, 17.5f },
			{ -5.0f, 0.0f, 22.5f },

			{ 5.0f, 0.0f, 17.5f },
			{ 5.0f, 0.0f, 22.5f },

			{ -5.0f, 0.0f, 27.5f },
			{ 0.0f, 0.0f, 27.5f },
			{ 5.0f, 0.0f, 27.5f }
		};

		gce::Vector3f32 allScale({ 5.0f, 1.0f, 5.0f });

		Texture* nether = AssetManager::GetInstance()->GetTexture("res/Textures/nether.png");

		for (int i = 0; i < allPos.size(); i++)
		{
			Geometry* newFloor = new Cube();
			gce::Vector3f32 newFloorPos = allPos[i];
			newFloor->SetPosition(newFloorPos + enterPointPos);
			newFloor->SetScale(allScale);
			newFloor->SetColor({ 0.612f, 0.0f, 0.0f });
			newFloor->SetTexture(*nether);
			m_vGeometries.push_back(newFloor);
		}

		mExitPoint = enterPointPos + allPos[0] + allPos[allPos.size() - 2];
	}

	//InvisibleWalls
	{
		//debug
		GameManager* gm = GameManager::GetInstance();
		
		//leftWalls
		{
			gce::Vector3f32 frontLeftWallPos = { -5.0f, 0.0f, 2.5f };
			InvisibleWall* frontLeftWall = new InvisibleWall({ frontLeftWallPos + enterPointPos });
			frontLeftWall->SetScale({ 5.0f, 5.0f, 5.0f });
			frontLeftWall->SetRayon(2.5f);
			frontLeftWall->SetOffset({ 0.0f,-1.0f,0.0f });
			m_vWalls.push_back(frontLeftWall);

			gce::Vector3f32 backLeftWallPos = { -5.0f, 0.0f, 7.5f };
			InvisibleWall* backLeftWall = new InvisibleWall({ backLeftWallPos + enterPointPos });
			backLeftWall->SetScale({ 5.0f, 5.0f, 5.0f });
			backLeftWall->SetRayon(2.5f);
			backLeftWall->SetOffset({ 0.0f,-1.0f,0.0f });
			m_vWalls.push_back(backLeftWall);
		}

		//rightWAlls
		{
			gce::Vector3f32 frontRightWallPos = { 5.0f, 0.0f, 2.5f };
			InvisibleWall* frontRightWall = new InvisibleWall({ frontRightWallPos + enterPointPos });
			frontRightWall->SetScale({ 5.0f, 5.0f, 5.0f });
			frontRightWall->SetRayon(2.5f);
			frontRightWall->SetOffset({ 0.0f,-1.0f,0.0f });
			m_vWalls.push_back(frontRightWall);

			gce::Vector3f32 backRightWallPos = { 5.0f, 0.0f, 7.5f };
			InvisibleWall* backRightWall = new InvisibleWall({ backRightWallPos + enterPointPos });
			backRightWall->SetScale({ 5.0f, 5.0f, 5.0f });
			backRightWall->SetRayon(2.5f);
			backRightWall->SetOffset({ 0.0f,-1.0f,0.0f });
			m_vWalls.push_back(backRightWall);
		}

		//holeWall
		{
			gce::Vector3f32 frontHoleWallPos = { 0.0f, 0.0f, 17.5f };
			InvisibleWall* frontHoleWall = new InvisibleWall({ frontHoleWallPos + enterPointPos });
			frontHoleWall->SetScale({ 5.0f, 5.0f, 5.0f });
			frontHoleWall->SetRayon(2.5f);
			frontHoleWall->SetOffset({ 0.0f,-1.0f,0.0f });
			m_vWalls.push_back(frontHoleWall);

			gce::Vector3f32 backHoleWallPos = { 0.0f, 0.0f, 22.5f };
			InvisibleWall* backHoleWall = new InvisibleWall({ backHoleWallPos + enterPointPos });
			backHoleWall->SetScale({ 5.0f, 5.0f, 5.0f });
			backHoleWall->SetRayon(2.5f);
			backHoleWall->SetOffset({ 0.0f,-1.0f,0.0f });
			m_vWalls.push_back(backHoleWall);
		}
	}

	//Obstacles
	Spike* spike1 = new Spike;
	spike1->Init();
	gce::Vector3f32 spikePos1 = { -1.0f, 2.0f, 26.0f };
	spike1->SetPosition(spikePos1 + enterPointPos);
	m_vObstacles.push_back(spike1);

	Spike* spike2 = new Spike;
	spike2->Init();
	gce::Vector3f32 spikePos2 = { 1.0f, 2.0f, 26.0f };
	spike2->SetPosition(spikePos2 + enterPointPos);
	m_vObstacles.push_back(spike2);

	for (int i = 0; i < 5; i++)
	{
		Box* box = new Box;
		box->Init();
		gce::Vector3f32 boxPos = { -7.0f + i, 0.8f, 20.0f };
		box->SetPosition(boxPos + enterPointPos);
		m_vObstacles.push_back(box);
	}

	Wall* wall1 = new Wall;
	wall1->Init();
	gce::Vector3f32 wallPos1 = { 6.5f, 1.0f, 22.0f };
	wall1->SetPosition(wallPos1 + enterPointPos);
	m_vObstacles.push_back(wall1);

	Wall* wall2 = new Wall;
	wall2->Init();
	gce::Vector3f32 wallPos2 = { 3.5f, 1.0f, 18.0f };
	wall2->SetPosition(wallPos2 + enterPointPos);
	m_vObstacles.push_back(wall2);
}
