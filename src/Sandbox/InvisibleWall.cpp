#include "pch.h"
#include "InvisibleWall.h"

#include "GameManager.h"

#define YPOS 1.5f

InvisibleWall::InvisibleWall(gce::Vector3f32 pos)
{
	m_pGameManager = GameManager::GetInstance();

	mRayon = 0.5f;

	mType = ColliderType::InvisibleWall;

	m_pGeoCollider = new Sphere;
	m_pGeoCollider->SetPosition(pos);

	m_pGameManager->AddCollider(this);

	m_vNoCollideWith.push_back(ColliderType::InvisibleWall);
	m_vNoCollideWith.push_back(ColliderType::Obstacle);
}

void InvisibleWall::SetScale(gce::Vector3f32 scale)
{
	m_pGeoCollider->SetScale(scale);
}

void InvisibleWall::OnCollision(Collider* other)
{
	if (other->IsType(ColliderType::Player))
	{
		if (other->GetPosition().y <= YPOS)
			m_pGameManager->PlayerFall();
	}
}
