#pragma once
#include "Position.h"
class Ship
{
public:
	static constexpr int MaxShipSize = 5;

	Ship() = default;
	//함선 배치하는 함수(InPosition은 배치될 좌표들의 시작주소, InSize는 좌표들의 개수)
	void Place(const Position* InPosition, int InSize);

	//명중 여부 체크하고 명중 처리 하는 함수
	//return : 명중 여부(이미 침몰한 배는 명중 안된 것으로 취급)
	//InAttackPos : 공격이 들어온 좌표
	bool CheakAndProcessHit(const Position& InAttackPos);

	inline bool IsSunk() const {return Hits >= Size;}

private:
	int Size = 0;
	Position Positions[MaxShipSize];

	int Hits = 0;
};

