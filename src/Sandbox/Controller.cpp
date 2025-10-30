#include "pch.h"
#include "Controller.h"

#include "GameManager.h"
#include "Character.h"

Controller::Controller()
{
	m_pGameManager = GameManager::GetInstance();

	m_pPlayer = m_pGameManager->GetPlayer();
}

void Controller::Update()
{
	// Gestion Input Player
	if (GetKeyDown(Keyboard::Q) || GetKeyDown(Keyboard::LEFT_ARROW))
	{
		m_pPlayer->GoLeft(true);
	}
	else if (GetKeyUp(Keyboard::Q) || GetKeyUp(Keyboard::LEFT_ARROW))
	{
		m_pPlayer->GoLeft(false);
	}

	if (GetKeyDown(Keyboard::D) || GetKeyDown(Keyboard::RIGHT_ARROW))
	{
		m_pPlayer->GoRight(true);
	}
	else if (GetKeyUp(Keyboard::D) || GetKeyUp(Keyboard::RIGHT_ARROW))
	{
		m_pPlayer->GoRight(false);
	}

	if (GetKeyDown(Keyboard::SPACE) || GetKeyDown(Keyboard::Z))
	{
		m_pPlayer->Jump();
	}
	
	if (GetButtonDown(Mouse::LEFT))
	{
		m_pPlayer->Shoot(true);
	}
	else if (GetButtonUp(Mouse::LEFT))
	{
		m_pPlayer->Shoot(false);
	}

	//Gestion input pause
	if (GetKeyDown(Keyboard::ESCAPE))
	{
		m_pGameManager->Pause();
	}
}
