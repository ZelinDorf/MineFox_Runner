#include "pch.h"
#include "Bullet.h"

void Bullet::Init()
{
	Entity::Init();

	m_pGeo = new Sphere;
	m_pGeo->SetScale({ 0.4f, 0.4f, 0.4 });
	m_pGeo->SetColor({ 1.0f, 1.0f, 1.0f });

	m_pGeoCollider = m_pGeo;
	mType = ColliderType::Bullet;
	m_pGameManager->AddCollider(this);
	m_pGameManager->AddEntity(this);
	mRayon = 0.2f;

	m_vNoCollideWith.push_back(ColliderType::Player);
	m_vNoCollideWith.push_back(ColliderType::InvisibleWall);
	m_vNoCollideWith.push_back(ColliderType::Obstacle);

	mName = "Bullet";
}

void Bullet::Destroy()
{
	mDelete = true;
}

void Bullet::Update()
{
	gce::Vector3f32 pos = m_pGeo->GetPosition();

	gce::Vector3f32 newPos = pos + mMove * m_pGameManager->GetDeltaTime();

	m_pGeo->SetPosition(newPos);

	mLifeProgress -= m_pGameManager->GetDeltaTime();

	if (mDelete || mLifeProgress <= 0)
	{
		m_pGameManager->RemoveCollider(this);
		m_pGameManager->RemoveEntity(this);

		delete this;
	}
}

void Bullet::OnCollision(Collider* other)
{
	if (other->GetType() == ColliderType::Destructible)
	{
		mDelete = true;
	}
}

