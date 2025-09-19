#include "Map.h"
#include <stdio.h>

void Map::PrintMap()
{
	for (int x = 0; x < MapYSize; x++)
	{
		printf("  %d",x);
	}
	printf("\n");
	for (int y = 0; y < MapYSize; y++)
	{
		printf("%d",y);
		for (int x = 0; x < MapXSize; x++)
		{
			printf(" ' ");
		}
		printf("\n");
	}
}
