#include "pch.h"

#include "GameManager.h"

int main()
{
    srand(time(NULL));

    GameManager* pInstance = GameManager::GetInstance();

    pInstance->InitGame();

    pInstance->RunGame();

    return 0;
}