#include "pch.h"
#include "Box.h"

void Box::Init()
{
	Obstacle::Init();

	Texture* plank = AssetManager::GetInstance()->GetTexture("res/Textures/plank.png");

	m_pGeo = new Cube();
	m_pGeo->SetTexture(*plank);
	m_pGeo->SetScale({1.0f, 0.2f, 1.0f});

	m_pGeoCollider = m_pGeo;
	mOffset = {0.0f, -0.4f, 0.0f};

	mRayon = 0.5f;
}