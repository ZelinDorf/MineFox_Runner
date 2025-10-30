#pragma once
#include "pch.h"

class Obstacle;
class InvisibleWall;

class Chunk
{
protected:
	std::vector<Geometry*> m_vGeometries;
	std::vector<InvisibleWall*> m_vWalls;

	gce::Vector3f32 mExitPoint;//defined in children
	std::vector<Obstacle*> m_vObstacles;

	GameManager* m_pGameManager = nullptr;

public:
	virtual void Create(gce::Vector3f32 enterPointPos);
	~Chunk();

	void MoveChunk(gce::Vector3f32 moveVect);

	void Draw(Window* pWindow);

	gce::Vector3f32 GetExitPoint() { return mExitPoint; }

};

