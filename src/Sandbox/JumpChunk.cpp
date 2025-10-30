#include "pch.h"
#include "JumpChunk.h"
#include "InvisibleWall.h"

void JumpChunk::Create(gce::Vector3f32 enterPointPos)
{
	Chunk::Create(enterPointPos);
	//floors
	{
		std::vector<gce::Vector3f32> allPos = {
			{ -5.0f, 0.0f, 2.5f },
			{ 0.0f, 0.0f, 2.5f },
			{ 5.0f, 0.0f, 2.5f },

			{ 0.0f, 0.0f, 12.5f },
			{ 5.0f, 0.0f, 12.5f },

			{ -5.0f, 0.0f, 17.5f },

			{ 5.0f, 0.0f, 22.5f },

			{ -5.0f, 0.0f, 27.5f },
			{ -5.0f, 0.0f, 32.5f },

			{ 5.0f, 0.0f, 32.5f },
			{ 5.0f, 0.0f, 37.5f },

			{ -5.0f, 0.0f, 42.5f },
			{ 0.0f, 0.0f, 42.5f },

			{ -5.0f, 0.0f, 52.5f },
			{ 0.0f, 0.0f, 52.5f },
			{ 5.0f, 0.0f, 52.5f }
		};

		gce::Vector3f32 allScale({ 5.0f, 1.0f, 5.0f });

		Texture* endStone = AssetManager::GetInstance()->GetTexture("res/Textures/endStone.png");

		for (int i = 0; i < allPos.size(); i++)
		{
			Geometry* newFloor = new Cube();
			gce::Vector3f32 newFloorPos = allPos[i];
			newFloor->SetPosition(newFloorPos + enterPointPos);
			newFloor->SetScale(allScale);
			newFloor->SetColor({ 0.961f, 0.91f, 0.69f });
			newFloor->SetTexture(*endStone);
			m_vGeometries.push_back(newFloor);
		}

		mExitPoint = enterPointPos + allPos[0] + allPos[allPos.size() - 1];
	}

	//InvisibleWalls
	{
		std::vector<gce::Vector3f32> allPos = {
			{ 5.0f, 0.0f, 7.5f },
			{ 0.0f, 0.0f, 7.5f },
			{ -5.0f, 0.0f, 7.5f },
			{ -5.0f, 0.0f, 12.5f },

			{ 5.0f, 0.0f, 17.5f },
			{ 0.0f, 0.0f, 17.5f },
			{ 0.0f, 0.0f, 22.5f },
			{ -5.0f, 0.0f, 22.5f },

			{ 5.0f, 0.0f, 27.5f },
			{ 0.0f, 0.0f, 27.5f },
			{ 0.0f, 0.0f, 32.5f },
			{ 0.0f, 0.0f, 37.5f },
			{ -5.0f, 0.0f, 37.5f },

			{ 5.0f, 0.0f, 42.5f },
			{ 5.0f, 0.0f, 47.5f },
			{ 0.0f, 0.0f, 47.5f },
			{ -5.0f, 0.0f, 47.5f }
		};

		gce::Vector3f32 allScale({ 5.0f, 5.0f, 5.0f });

		for (int i = 0; i < allPos.size(); i++)
		{
			InvisibleWall* newWall = new InvisibleWall({ allPos[i] + enterPointPos});
			newWall->SetScale(allScale);
			newWall->SetOffset({ 0.0f,-1.0f,0.0f });
			newWall->SetRayon(2.5f);
			m_vWalls.push_back(newWall);
		}
	}

}
