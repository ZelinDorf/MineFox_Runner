#include "pch.h"
#include "Chunk.h"

#include "GameManager.h"
#include "Obstacle.h"
#include "InvisibleWall.h"

void Chunk::Create(gce::Vector3f32 enterPointPos)
{
	m_pGameManager = GameManager::GetInstance();
}

Chunk::~Chunk()
{
	GameManager* pGameManager = GameManager::GetInstance();

	for (Obstacle* obstacle : m_vObstacles)
	{
		pGameManager->RemoveEntity(obstacle);
		pGameManager->RemoveCollider(obstacle);
	}

	for (InvisibleWall* wall : m_vWalls)
	{
		pGameManager->RemoveCollider(wall);
	}

	m_vGeometries.clear();
	m_vObstacles.clear();
	m_vWalls.clear();
}

void Chunk::MoveChunk(gce::Vector3f32 moveVect)
{
	for (Geometry* geo : m_vGeometries)
	{
		gce::Vector3f32 pos = geo->GetPosition() + moveVect;
		
		geo->SetPosition(pos);
	}

	for (Obstacle* obstacle : m_vObstacles)
	{
		gce::Vector3f32 pos = obstacle->GetPosition() + moveVect;

		obstacle->SetPosition(pos);
	}

	for (InvisibleWall* wall : m_vWalls)
	{
		gce::Vector3f32 pos = wall->GetPosition() + moveVect;

		wall->SetPosition(pos);
	}

	mExitPoint += moveVect;
}

void Chunk::Draw(Window* pWindow)
{
	for (Geometry* geo : m_vGeometries)
	{
		pWindow->Draw(*geo);
	}
}
