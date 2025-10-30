#include "pch.h"
#include "Destructible.h"

#include "ChunkManager.h"

void Destructible::Init()
{
	Obstacle::Init();

	mType = ColliderType::Destructible;

	Texture* leaves = AssetManager::GetInstance()->GetTexture("res/Textures/leaves.png");

	m_pGeo = new Cube();
	m_pGeo->SetColor({ 0.0f, 0.659f, 0.063f });
	m_pGeo->SetTexture(*leaves);


	m_pGeoCollider = m_pGeo;

	mRayon = 0.5f;

	mName = "Destructible";
}

void Destructible::Update()
{
	if (mDelete)
	{
		m_pGameManager->RemoveCollider(this);
		m_pGameManager->RemoveEntity(this);

		delete this;
	}
}

void Destructible::Destroy()
{
	mDelete = true;
	m_pChunkManager->RemoveDestructible(this);
}

void Destructible::Move(gce::Vector3f32 move)
{
	gce::Vector3f32 pos = m_pGeo->GetPosition() + move;

	m_pGeo->SetPosition(pos);
}

void Destructible::OnCollision(Collider* other)
{
	if (other->GetType() == ColliderType::Bullet)
	{
		mDelete = true;
		m_pChunkManager->RemoveDestructible(this);
		m_pGameManager->AddToScore(20);
	}
	else if (other->GetType() == ColliderType::Player)
	{
		m_pGameManager->Restart();
	}
}
