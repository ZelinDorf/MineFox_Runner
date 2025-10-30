#include "pch.h"
#include "Obstacle.h"

#include "GameManager.h"

void Obstacle::Init()
{
	Entity::Init();

	mType = ColliderType::Obstacle;
	m_pGameManager->AddEntity(this);
	m_pGameManager->AddCollider(this);
	mRayon = 0.5f;
	m_vNoCollideWith.push_back(ColliderType::Obstacle);
	m_vNoCollideWith.push_back(ColliderType::InvisibleWall);
}

void Obstacle::OnCollision(Collider* other)
{
	m_pGameManager->Restart();
}