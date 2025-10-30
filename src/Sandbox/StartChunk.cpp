#include "pch.h"
#include "StartChunk.h"

void StartChunk::Create(gce::Vector3f32 enterPointPos)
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
			{ 5.0f, 0.0f, 12.5f },

			{ -5.0f, 0.0f, 17.5f },
			{ 0.0f, 0.0f, 17.5f },
			{ 5.0f, 0.0f, 17.5f },

			{ -5.0f, 0.0f, 22.5f },
			{ 0.0f, 0.0f, 22.5f },
			{ 5.0f, 0.0f, 22.5f }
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
}
