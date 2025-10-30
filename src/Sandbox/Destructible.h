#pragma once
#include "Obstacle.h"

class ChunkManager;

class Destructible : public Obstacle
{
private:
	bool mDelete = false;

	ChunkManager* m_pChunkManager = nullptr;

public:
	void Init() override;
	void Update() override;
	void Destroy() override;

	void Move(gce::Vector3f32 move);

	void OnCollision(Collider* other) override;

	void SetChunkManager(ChunkManager* manager) { m_pChunkManager = manager; }
};

