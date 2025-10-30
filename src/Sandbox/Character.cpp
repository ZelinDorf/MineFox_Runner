#include "pch.h"
#include "Character.h"

#include "Bullet.h"
#include "RunnerCamera.h"

#define YPOS 1.5f
#define LIMITX 7.5f
#define GRAVITY_FORCE 9.81f

void Character::Init()
{
	Entity::Init();

	m_pGeo = new Custom("res/Obj/fox.obj");
	m_pGeo->SetPosition({0.0f, YPOS, 0.0f});
	m_pGeo->SetScale({ 0.1f, 0.1f, 0.1f });
	m_pGeo->SetRotation({ 0.0f, 90.0f, 0.0f });

	Texture* texture = AssetManager::GetInstance()->GetTexture("res/Textures/Fox.png");
	m_pGeo->SetTexture(*texture);

	m_pGeoCollider = m_pGeo;
	SetOffset({ 0.0f, -0.5f, 0.0f });
	mType = ColliderType::Player;
	m_pGameManager->AddCollider(this);
	mRayon = 0.5f;

	mShootProgress = mShootTime;
	mFallProgress = mFallTime;

	m_pCamera = m_pGameManager->GetCamera();
	m_pCamera->UpdatePos();
}

void Character::Update()
{
	gce::Vector3f32 newPos = m_pGeo->GetPosition();

	bool isRotateCamera = m_pGameManager->IsRotateCamera();

	//Update Left/Right
	if (mIsGoingLeft)
	{
		newPos += gce::Vector3f32(-1.0f, 0.0f, 0.0f) * mSpeed * m_pGameManager->GetDeltaTime();

		if (isRotateCamera)
			m_pCamera->GetCamera()->AddRotation({ 0.0f, -0.2f, 0.0f });
	}

	if (mIsGoingRight)
	{
		newPos += gce::Vector3f32(1.0f, 0.0f, 0.0f) * mSpeed * m_pGameManager->GetDeltaTime();

		if (isRotateCamera)
			m_pCamera->GetCamera()->AddRotation({ 0.0f, 0.2f, 0.0f });
	}
	m_pGeo->SetPosition(newPos);

	//Update Jump if needed
	if (mIsJumping)
	{
		JumpUpdate(newPos);
	}

	if ((mIsGoingLeft || mIsGoingRight || mIsJumping || mIsFalling) && isRotateCamera == false)
		m_pCamera->UpdatePos();

	//Shoot
	mShootProgress -= m_pGameManager->GetDeltaTime();

	if (mIsShooting)
		ShootUpdate();

	//Check position
	if (newPos.y <= YPOS && mIsFalling == false)
	{
		if (newPos.x < -LIMITX || newPos.x > LIMITX)
		{
			mIsFalling = true;
		}
	}

	//Check fall
	if (mIsFalling)
	{
		FallUpdate(newPos);
	}
}

void Character::JumpUpdate(gce::Vector3f32 pos)
{
	gce::Vector3f32 newPos = pos + gce::Vector3f32(0.0f, -1.0f, 0.0f) * -mCurrentJumpForce * m_pGameManager->GetDeltaTime();

	mCurrentJumpForce -= GRAVITY_FORCE * m_pGameManager->GetDeltaTime() * mAcceleration;

	if (newPos.y <= YPOS)
	{
		mIsJumping = false;
		mAcceleration = 1.0f;

		newPos.y = YPOS;
	}

	m_pGeo->SetPosition(newPos);
	MoveRotation();
}

void Character::ShootUpdate()
{
	if (mShootProgress <= 0)
	{
		mShootProgress = mShootTime;

		Bullet* bullet = new Bullet;
		bullet->Init();
		bullet->SetPosition(m_pGeo->GetPosition());
	}
}

void Character::FallUpdate(gce::Vector3f32 pos)
{
	mFallProgress -= m_pGameManager->GetDeltaTime();

	gce::Vector3f32 newPos = pos + gce::Vector3f32(0.0f, -1.0f, 0.0f) * -mFallForce * m_pGameManager->GetDeltaTime();

	mFallForce -= GRAVITY_FORCE * m_pGameManager->GetDeltaTime();

	if (mFallProgress <= 0)
	{
		mIsFalling = false;

		newPos.y = YPOS;

		mFallProgress = mFallTime;

		m_pGameManager->Restart();
	}
	else
	{
		m_pGeo->SetPosition(newPos);
		MoveRotation();
	}	
}

void Character::Fall()
{
	mIsFalling = true;
}

void Character::GoLeft(bool isGoing)
{
	mIsGoingLeft = isGoing;

	MoveRotation();
}

void Character::GoRight(bool isGoing)
{
	mIsGoingRight = isGoing;

	MoveRotation();
}

void Character::Jump()
{
	if (mIsJumping == false)
	{
		mIsJumping = true;
		mCurrentJumpForce = mJumpForce;
	}
	else
	{
		mAcceleration = 10.0f;
	}

	MoveRotation();
}

void Character::MoveRotation()
{
	// Gestion Rotate Player
	if (mIsGoingLeft)
	{
		m_pGeo->SetRotation({ 0.0f, 45.0f, 0.0f });
	}

	else if (mIsGoingRight)
	{
		m_pGeo->SetRotation({ 0.0f, 135.0f, 0.0f });
	}

	else if (mIsJumping)
	{
		m_pGeo->SetRotation({ 0.0f, 90.0f, -45.0f});
	}

	else if (mIsFalling)
	{
		m_pGeo->SetRotation({ 0.0f, 90.0f, 45.0f });
	}

	else
	{
		m_pGeo->SetRotation({ 0.0f, 90.0f, 0.0f });
	}
}

void Character::Shoot(bool isShooting)
{
	mIsShooting = isShooting;
}

void Character::Reset()
{
	mIsGoingLeft = false;
	mIsGoingRight = false;
	mIsJumping = false;
	mCurrentJumpForce = 0.0f;

	m_pGeo->SetPosition({ 0.0f, YPOS, 0.0f });

	MoveRotation();
	m_pCamera->UpdatePos();
}