#pragma once

class Entity;

class RunnerCamera
{
private:
	Camera* m_pCamera = nullptr;

	Entity* m_pPlayer = nullptr;

	gce::Vector3f32 mPosFromPlayer = {0.0f, 4.0f, -18.0f};

public:
	RunnerCamera();
	~RunnerCamera() {};

	void SetPlayer(Entity* pPlayer) { m_pPlayer = pPlayer; }

	void UpdatePos();

	Camera* GetCamera() { return m_pCamera; }
};

