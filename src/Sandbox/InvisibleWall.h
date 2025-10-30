#pragma once
#include "Collider.h"

class GameManager;

class InvisibleWall : public Collider
{
private:
	GameManager* m_pGameManager = nullptr;

public:
	InvisibleWall(gce::Vector3f32 pos);

	void SetScale(gce::Vector3f32 scale);
	void SetRayon(float radius) { mRayon = radius; }

	void OnCollision(Collider* other) override;
};

