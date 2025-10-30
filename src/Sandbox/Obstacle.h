#pragma once
#include "Entity.h"
#include "Collider.h"

class Obstacle : public Entity, public Collider
{
public:
	virtual void Init() override;
	virtual void Update() override {};

	void OnCollision(Collider* other) override;
};

