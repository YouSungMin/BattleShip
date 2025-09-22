#pragma once
#include "HiddenMap.h"
#include "PlayerMap.h"
#include "ShipManager.h"
#include "Position.h"

class GameManager
{
public:
	GameManager();
	void Play();
private:

	static constexpr int MaxTurns = 50;

	// 공격 함수
	bool Shoot(int InX,int InY);

	// 입력 처리 함수
	void HandleInput();

	void PrintGameState() const;

	void PrintGameResult() const;

	//게임이 끝났는지만 체크
	inline bool IsGameOver() const{ return TurnRemains <= 0 || EnemyFleet.IsAllSunk();}

	// 배가 배치되는 맵(플레이어에게 안보임)
	HiddenMap GameHiddenMap;

	PlayerMap GamePlayerMap;

	ShipManager EnemyFleet;

	int TurnRemains = MaxTurns;

	bool IsTestMode = false;
};

