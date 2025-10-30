#pragma once
#include "Obstacle.h"

class GameManager;

class Crystal : public Obstacle
{
private:
	GameManager* m_pGameManager = nullptr;

	float mRotateAngle = 45.0f;

public:
	void Init() override;
	void Update() override;
};

