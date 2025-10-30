#include "pch.h"
#include "Wall.h"

void Wall::Init()
{
	Obstacle::Init();

	Texture* wood = AssetManager::GetInstance()->GetTexture("res/Textures/wood.png");

	m_pGeo = new Cube();
	m_pGeo->SetTexture(*wood);

	m_pGeoCollider = m_pGeo;

	mRayon = 0.5f;
}