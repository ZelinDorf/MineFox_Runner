#pragma once

class Character;
class GameManager;

class Controller
{
private:
	Character* m_pPlayer = nullptr;
	GameManager* m_pGameManager = nullptr;

public:
	Controller();

	void Update();
};

