#include "pch.h"
#include "Spike.h"

void Spike::Init()
{
	Obstacle::Init();

	Texture* pala = AssetManager::GetInstance()->GetTexture("res/Textures/dripstone.png");

	m_pGeo = new Pyramide;
	m_pGeo->SetTexture(*pala);
	m_pGeo->SetScale({1.8f, 3.0f, 1.8f});

	m_pGeoCollider = m_pGeo;
	mOffset = {0.0f, -0.5f, 0.0f};

	mRayon = 0.5f;

	
}