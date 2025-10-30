#pragma once
#include "pch.h"
#include <iostream>
#include <chrono>

class Entity;
class Character;
class PhysicManager;
class Collider;
class RunnerCamera;
class ChunkManager;
class Controller;

class InvisibleWall;

class GameManager
{
private:
	static GameManager* m_pInstance;

	Window* m_pWindow = nullptr;
	RunnerCamera* m_pCamera = nullptr;
	Controller* m_pController = nullptr;

	std::vector<Entity*> m_vEntity;
	std::vector<Collider*> m_vCollider;

	Character* m_pPlayer = nullptr;

	PhysicManager* m_pPhysicManager = nullptr;

	ChunkManager* m_pChunkManager = nullptr;

	std::chrono::steady_clock::time_point mLastTime;
	float mDeltaTime = 0.0f;
	float mTime = 0.0f;

	std::vector<Plane*> m_vSky;

	int mScore = 0;
	Text* mTextScore = nullptr;

	//2 style de camera
	bool mIsRotateCamera = true;

	bool mIsPaused = true;

	void Draw();
	void Update();

public:
	static GameManager* GetInstance();

	void InitGame();
	void RunGame();

	void Pause();

	void Restart();

	void AddEntity(Entity* entity);
	void RemoveEntity(Entity* entity);

	void AddCollider(Collider* entity);
	void RemoveCollider(Collider* entity);

	static int GenerateRandomNumber(int min, int max);

	float GetDeltaTime() { return mDeltaTime; }
	float GetTime() { return mTime; }
	Character* GetPlayer() { return m_pPlayer; }
	RunnerCamera* GetCamera() { return m_pCamera; }

	bool IsRotateCamera() { return mIsRotateCamera; }

	void PlayerFall();

	void AddToScore(int value) { mScore += value; }
};

