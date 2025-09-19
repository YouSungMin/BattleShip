#pragma once
class Map
{
public:
	
	void PrintMap();
private:
	static const int MapXSize = 10;
	static const int MapYSize = 10;
	char GameMap[MapYSize][MapYSize] = {0};
};
