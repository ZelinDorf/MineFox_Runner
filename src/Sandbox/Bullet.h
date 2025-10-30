#pragma once
#include "Entity.h"
#include "Collider.h"

class Bullet : public Entity, public Collider 
{
private:
	gce::Vector3f32 mMove = {0.0f, 0.0f, 10.0f};

	bool mDelete = false;

	float mLifeProgress = 4.0f;

public:
	void Init() override;
	void Destroy() override;

	void Update() override;

	void OnCollision(Collider* other);
};

