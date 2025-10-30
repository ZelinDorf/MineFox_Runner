#include "pch.h"
#include "ForwardChunk.h"

#include "Wall.h"
#include "Spike.h"
#include "Box.h"

void ForwardChunk::Create(gce::Vector3f32 enterPointPos)
{
	//floors
	{
		std::vector<gce::Vector3f32> allPos = {
			{ -5.0f, 0.0f, 2.5f },
			{ 0.0f, 0.0f, 2.5f },
			{ 5.0f, 0.0f, 2.5f },

			{ -5.0f, 0.0f, 7.5f },
			{ 0.0f, 0.0f, 7.5f },
			{ 5.0f, 0.0f, 7.5f },

			{ -5.0f, 0.0f, 12.5f },
			{ 0.0f, 0.0f, 12.5f },
			{ 5.0f, 0.0f, 12.5f }
		};

		gce::Vector3f32 allScale({ 5.0f, 1.0f, 5.0f });

		Texture* grass = AssetManager::GetInstance()->GetTexture("res/Textures/grass.png");

		for (int i = 0; i < allPos.size(); i++)
		{
			Geometry* newFloor = new Cube();
			gce::Vector3f32 newFloorPos = allPos[i];
			newFloor->SetPosition(newFloorPos + enterPointPos);
			newFloor->SetScale(allScale);
			newFloor->SetColor({ 0.231f, 0.651f, 0.043f });
			newFloor->SetTexture(*grass);
			m_vGeometries.push_back(newFloor);
		}

		mExitPoint = enterPointPos + allPos[0] + allPos[allPos.size() - 1];
	}

	//Obstacles
	for (int i = 0; i < 12; i++)
	{
		int offsetX = i;
		int offsetY = 0;

		if (i >= 6)
		{
			offsetY = 1;
			offsetX -= 6;
		}

		Wall* wall = new Wall;
		wall->Init();
		gce::Vector3f32 wallPos = { 7.0f - offsetX, 1.0f + offsetY, 3.0f };
		wall->SetPosition(wallPos + enterPointPos);
		m_vObstacles.push_back(wall);
	}

	Spike* spike1 = new Spike;
	spike1->Init();
	gce::Vector3f32 spikePos1 = {-6.5f, 2.0f, 13.5f};
	spike1->SetPosition(spikePos1 + enterPointPos);
	m_vObstacles.push_back(spike1);

	Spike* spike2 = new Spike;
	spike2->Init();
	gce::Vector3f32 spikePos2 = { 6.5f, 2.0f, 13.5f };
	spike2->SetPosition(spikePos2 + enterPointPos);
	m_vObstacles.push_back(spike2);

	for (int i = 0; i < 11; i++)
	{
		Box* box = new Box;
		box->Init();
		gce::Vector3f32 boxPos = { 5.0f - i, 0.8f, 14.0f };
		box->SetPosition(boxPos + enterPointPos);
		m_vObstacles.push_back(box);
	}
}