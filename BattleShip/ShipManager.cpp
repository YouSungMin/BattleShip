#include "ShipManager.h"
#include "Map.h"
#include <random>

void ShipManager::PlaceAllShips(HiddenMap& InMap)
{
    static constexpr int ShipSizes[ShipTypeCount] = { 5, 4, 3, 2 };

    // 배 하나씩 배치
    for (int i = 0; i < ShipTypeCount; i++)
    {
        bool IsPlaced = false;
        while (!IsPlaced)
        {
            int x = rand() % Map::MapSize;
            int y = rand() % Map::MapSize;
            bool IsHorizontal = rand() % 2 == 0;

            if (CanPlaceShip(x, y, ShipSizes[i], IsHorizontal, InMap))
            {
                Position PlacePosition[Ship::MaxShipSize];
                for (int j = 0; j < ShipSizes[i]; j++)
                {
                    int NewX = x + (IsHorizontal ? j : 0);
                    int NewY = y + (IsHorizontal ? 0 : j);
                    InMap.SetCellType(NewX,NewY,CellType::Ship); // 맵에 기록
                    PlacePosition[j] = Position(NewX,NewY); // 배치 좌표 기록
                }
                Ships[i].Place(PlacePosition,ShipSizes[i]); //실제 배치
                IsPlaced = true;
            }
        }
    }
}

bool ShipManager::ProcessAttack(const Position& InAttackPos)
{
    ShipJustSunk = false;

    for (int i = 0; i < ShipTypeCount; i++)
    {
        if (Ships[i].IsSunk())
        {
            continue; // 가라앉은 배는 스킵
        }
        if (Ships[i].CheakAndProcessHit(InAttackPos))
        {
            if (Ships[i].IsSunk())
            {
                SunkShipCount++;
                ShipJustSunk = true;
            }
            return true; // 맞았다
        }
    }
    return false; //빗나갔다
}

bool ShipManager::CanPlaceShip(int InX, int InY, int InSize, bool InHorizontal, const HiddenMap& InMap) const
{
    for (int i = 0; i < InSize; i++)
    {
        int NewX = InX + (InHorizontal ? i : 0);
        int NewY = InY + (InHorizontal ? 0 : i);
        if (!Map::IsValidPosition(NewX, NewY))
        {
            return false; //맵 안이 아니면 배치 불가
        }
        if (!InMap.IsCellEmpty(NewX, NewY))
        {
            return false; //해당 셀이 비어있지 않으면 배치 불가
        }
    }
    return true;
}
