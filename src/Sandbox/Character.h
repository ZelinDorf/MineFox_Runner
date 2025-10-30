#pragma once
#include "Entity.h"
#include "Collider.h"

class RunnerCamera;

class Character : public Entity, public Collider
{
private:
	bool mIsGoingLeft = false;
	bool mIsGoingRight = false;

	bool mIsJumping = false;
	int mJumpForce = 6;
	float mCurrentJumpForce = 0.0f;
	float mAcceleration = 1.0f;

	bool mIsFalling = false;
	float mFallTime = 2.0f;
	float mFallProgress;
	float mFallForce = -5.0f;

	float mSpeed = 5.0f;

	//bullet
	float mShootTime = 0.5f;
	float mShootProgress;
	bool mIsShooting = false;
	//

	RunnerCamera* m_pCamera = nullptr;

	void JumpUpdate(gce::Vector3f32 pos);
	void ShootUpdate();
	void FallUpdate(gce::Vector3f32 pos);

	void MoveRotation();

public:
	void Init() override;	
	void Update() override;	

	void GoLeft(bool isGoing);
	void GoRight(bool isGoing);
	void Jump();

	void Fall();
	void Shoot(bool isShooting);

	void Reset();
};

