#pragma once

class GameManager;

class Entity
{
protected:
	Geometry* m_pGeo = nullptr;

	std::string mName = "Entity";

	GameManager* m_pGameManager = nullptr;

public:
	virtual void Init();
	virtual void Destroy() {};

	virtual void Update() = 0;

	Geometry* GetGeo() { return m_pGeo; }
	bool IsName(std::string name) { return mName == name; }
};

