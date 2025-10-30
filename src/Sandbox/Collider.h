#pragma once

struct ColliderType
{
	enum  Type {
		Default,
		Player,
		Obstacle,
		InvisibleWall,
		Bullet,
		Destructible
	};
};

class Collider
{
protected:
	float mRayon = 0.0f;

	int mType = ColliderType::Default;

	Geometry* m_pGeoCollider;

	bool mBounce = false;
	bool mIsStatic = true;
	gce::Vector3f32* m_pVelocity;

	gce::Vector3f32 mForce = { 0.0f, 0.0f, 0.0f };

	gce::Vector3f32 mOffset = { 0.0f, 0.0f, 0.0f };
	

public:
	std::vector<int> m_vNoCollideWith;

	virtual void OnCollision(Collider* other) {};

	gce::Vector3f32 GetPosition() { return m_pGeoCollider->GetPosition(); }
	gce::Vector3f32 GetPositionWithOffset() { return m_pGeoCollider->GetPosition() + mOffset; }
	void SetPosition(gce::Vector3f32 pos) { m_pGeoCollider->SetPosition(pos); }
	void SetOffset(gce::Vector3f32 offset) { mOffset = offset; }

	float GetRayon() { return mRayon; }
	bool IsStatic() { return mIsStatic; }
	bool IsBounce() { return mBounce; }
	bool IsType(int type) { return mType == type; }

	gce::Vector3f32* GetVelocity() { return m_pVelocity; }
	int GetType() { return mType; }
};

