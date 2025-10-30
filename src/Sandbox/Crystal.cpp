#include "pch.h"
#include "Crystal.h"

void Crystal::Init()
{
	Obstacle::Init();

	m_pGameManager = GameManager::GetInstance();

	Texture* endCrystal = AssetManager::GetInstance()->GetTexture("res/Textures/endCrystal.png");

	m_pGeo = new Cube();
	m_pGeo->SetTexture(*endCrystal);
	m_pGeo->SetRotation({45.0f, 45.0f, 0.0f});

	m_pGeoCollider = m_pGeo;

	mRayon = 0.5f;
}

void Crystal::Update()
{
	//rotation
	gce::Vector3f32 currentRotate = m_pGeo->GetDegreesRotation();

	m_pGeo->SetRotation({currentRotate.x, mRotateAngle * m_pGameManager->GetDeltaTime() + currentRotate.y, currentRotate.z});

	//deplacement
	gce::Vector3f32 currentPos = m_pGeo->GetPosition();

	m_pGeo->SetPosition({cosf(m_pGameManager->GetTime()) * 4 + 3, currentPos.y, currentPos.z});
}
