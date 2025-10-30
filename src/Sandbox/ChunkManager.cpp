#include "pch.h"
#include "ChunkManager.h"
#include "GameManager.h"

#include "StartChunk.h"
#include "ForwardChunk.h"
#include "S_Chunk.h"
#include "LollipopChunk.h"
#include "JumpChunk.h"
#include "Destructible.h"

#define CHUNK_NB 3

void ChunkManager::Init()
{
	m_pGameManager = GameManager::GetInstance();

	//Generation des premiers chunks
	StartChunk* firstChunk = new StartChunk();
	firstChunk->Create({ 0.0f, 0.0f, 0.0f });
	m_vChunk.push_back(firstChunk);

	for (int i = 0; i < mNbChunkToGenerate; i++)
	{
		Chunk* latestChunk = m_vChunk[m_vChunk.size() - 1];

		GenerateChunk(latestChunk->GetExitPoint());
	}

	mCurrentSpeed = mSpeed;
}

void ChunkManager::Update(float deltaTime)
{
	//Deplacement de tout les chunks
	for (Chunk* pChunk : m_vChunk)
	{
		pChunk->MoveChunk(gce::Vector3f32(0.0f, 0.0f, -1.0f) * deltaTime * mCurrentSpeed);
	}

	for (Destructible* destructible : m_vDestructibles)
	{
		destructible->Move(gce::Vector3f32(0.0f, 0.0f, -1.0f) * deltaTime * mCurrentSpeed);
	}

	//Verifier si il y a besoin d'en supprimer et generer un nouveau
	Chunk* firstChunk = m_vChunk[0];
	if (firstChunk->GetExitPoint().z <= -5.0f)
	{
		DeleteChunk();
		GenerateChunk(m_vChunk[m_vChunk.size() - 1]->GetExitPoint());
	}

	//
	mCurrentSpeed += mAcceleration * m_pGameManager->GetDeltaTime();
}

void ChunkManager::Draw()
{
	for (Chunk* pChunk : m_vChunk)
	{
		pChunk->Draw(m_pWindow);
	}
}

void ChunkManager::GenerateChunk(gce::Vector3f32 pos)
{
	int chunkId = GameManager::GenerateRandomNumber(0, CHUNK_NB);
	Chunk* newChunk = nullptr;

	switch (chunkId)
	{
	case 0:
		newChunk = new ForwardChunk();
		break;
	case 1:
		newChunk = new S_Chunk();
		break;
	case 2:
		newChunk = new LollipopChunk();
		break;
	case 3:
		newChunk = new JumpChunk();
		break;
	default:
		break;
	}

	newChunk->Create(pos);
	m_vChunk.push_back(newChunk);

	//Check if we create a destrutible wall
	int spawn = GameManager::GenerateRandomNumber(0, mProbaWall);

	if (spawn == 0)
	{
		for (int i = 0; i < 30; i++)
		{
			int offsetX = i;
			int offsetY = 0;

			if (i >= 15)
			{
				offsetY = 1;
				offsetX -= 15;
			}

			Destructible* destructible = new Destructible;
			destructible->Init();
			destructible->SetPosition(pos + gce::Vector3f32(-7.0f + offsetX, 1.0f + offsetY, 0.0f));
			destructible->SetChunkManager(this);
			m_vDestructibles.push_back(destructible);
		}		
	}
}

void ChunkManager::DeleteChunk()
{
	Chunk* chunkToDelete = m_vChunk[0];
	m_vChunk.erase(m_vChunk.begin());

	delete chunkToDelete;

	m_pGameManager->AddToScore(100);
}

void ChunkManager::RemoveDestructible(Destructible* destructible)
{
	bool found = false;

	int i = 0;

	while (found == false && i < m_vDestructibles.size())
	{
		if (m_vDestructibles[i] == destructible)
		{
			found = true;
			m_vDestructibles.erase(m_vDestructibles.begin() + i);
		}

		i++;
	}
}

void ChunkManager::Reset()
{
	for (int i = m_vChunk.size(); i > 0; i--)
	{
		DeleteChunk();
	}

	mCurrentSpeed = mSpeed;

	Init();
}