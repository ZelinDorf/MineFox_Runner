#pragma once

class Chunk;
class Destructible;
class GameManager;

class ChunkManager
{
private:
	std::vector<Chunk*> m_vChunk;

	Window* m_pWindow = nullptr;

	float mSpeed = 10.0f;
	float mCurrentSpeed;
	float mAcceleration = 0.1f;

	int mNbChunkToGenerate = 6;

	int mProbaWall = 4;
	std::vector<Destructible*> m_vDestructibles;

	GameManager* m_pGameManager = nullptr;

	void GenerateChunk(gce::Vector3f32 pos);

	void DeleteChunk();

public:
	void Init();
	void SetWindow(Window* pWindow) { m_pWindow = pWindow; }

	void Update(float deltaTime);

	void Draw();

	void RemoveDestructible(Destructible* destructible);

	void Reset();
};

