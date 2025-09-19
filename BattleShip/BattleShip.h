#pragma once
class BattleShip
{
public:
	BattleShip(int InShipSize)
		:ShipSize(InShipSize)
	{
		
	}

private:
	int ShipSize = 0;
	int xCoords[5] = {};
	int yCoords[5] = {};
};

