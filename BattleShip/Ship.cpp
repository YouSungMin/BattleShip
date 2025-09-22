#include "Ship.h"

void Ship::Place(const Position* InPosition, int InSize)
{
	Size = InSize;
	Hits = 0;
	for (int i = 0; i < Size; i++)
	{
		Positions[i] = InPosition[i];
	}
	for (int i = Size; i < MaxShipSize; i++)
	{
		Positions[i] = Position(-1,-1); //안쓰는 곳은 불가능한 좌표로 초기화
	}
}

bool Ship::CheakAndProcessHit(const Position& InAttackPos)
{
	if(IsSunk())
		return false;

	for (int i = 0; i < Size; i++)
	{
		if (Positions[i] == InAttackPos)
		{
			Hits++;
			return true;
		}
	}

	return false;
}
