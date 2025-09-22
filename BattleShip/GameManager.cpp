#include "GameManager.h"
#include <iostream>

GameManager::GameManager()
{
	EnemyFleet.PlaceAllShips(GameHiddenMap);
}

void GameManager::Play()
{
	printf("게임을 시작합니다 모든 적 함선을 %d턴 안에 침몰시키세요.\n",MaxTurns);

	while (!IsGameOver())
	{
		PrintGameState();
		HandleInput();
		TurnRemains--;
	}
	PrintGameResult();
}

bool GameManager::Shoot(int InX, int InY)
{
	if (!Map::IsValidPosition(InX, InY))
	{
		printf("잘못된 좌표입니다.\n");
		return false;
	}
	if (!GamePlayerMap.IsCellEmpty(InX, InY))
	{
		printf("이미 공격한 좌표입니다.\n");
		return false;
	}
	Position AttackPos(InX,InY);
	if (EnemyFleet.ProcessAttack(AttackPos))
	{
		GamePlayerMap.SetCellType(AttackPos,CellType::Hit);
		printf("명중!\n");
		if (EnemyFleet.WasShipJustSunk())
		{
			printf("배가 침몰했습니다.\n");
		}
	}
	else
	{
		GamePlayerMap.SetCellType(AttackPos,CellType::Miss);
		printf("빗나갔습니다.\n");
	}
	return true;
}

void GameManager::HandleInput()
{
	int x;
	int y;
	printf("공격 좌표를 입력하세요(x y) : ");
	std::cin>>x>>y;
	Shoot(x,y);
}

void GameManager::PrintGameState() const
{
	if (IsTestMode)
	{
		GameHiddenMap.PrintMap();
	}
	GamePlayerMap.PrintMap();
	printf("남은 턴 수 : %d\n", TurnRemains);
	printf("남은 적 함선의 수 : %d\n", EnemyFleet.GetAliveShipCount());
}

void GameManager::PrintGameResult() const
{
	if (EnemyFleet.IsAllSunk())
	{
		printf("승리!\n");
	}
	else
	{
		printf("패배\n");
	}
}
