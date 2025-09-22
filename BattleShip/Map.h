#pragma once
#include <cstdint>
#include "Position.h"
#include "stdio.h"
using uint8 = uint8_t;

enum class CellType : uint8 //맵에 배치되는것들의 종류를 나타냄
{
	Empty, // 빈칸
	Ship,  // 배가 배치
	Hit,   // 명중
	Miss   // 빗나감
};
class Map
{
public:
	static constexpr int MapSize = 10; //맵 크기
	
	Map()
	{
		for (int y = 0; y < MapSize; y++)
		{
			for (int x = 0; x < MapSize; x++)
			{
				Cells[y][x] = CellType::Empty;
			}
		}
	}
	virtual ~Map() = default;

	// 맵 출력 함수 상속 받은 클래스에서 반드시 구현 해야한다.( 출력내용이 달라서 )
	virtual void PrintMap() const = 0;

	// 지정된 좌표의 셀값을 리턴하는 함수
	//inline CellType GetCellType(int InX, int InY) const
	//{
	//	if (IsValidPosition(InX, InY) == false)
	//	{
	//		return CellType::Empty; //맵 범위를 벗어나면 빈 것으로 처리
	//	}
	//	return Cells[InY][InX];
	//}

	//inline CellType GetCellType(Position& InPosition) const
	//{
	//	return GetCellType(InPosition.x, InPosition.y);
	//}

	//지정좌표 셀이 비어있는지 확인하는 함수
	inline bool IsCellEmpty(int InX, int InY) const
	{
		if(IsValidPosition(InX, InY))
			return Cells[InX][InY] == CellType::Empty;
		return false;
	}


	inline void SetCellType(int InX, int InY, CellType InType)
	{
		if (IsValidPosition(InX, InY))
		{
			Cells[InY][InX] = InType;
		}
	}

	inline void SetCellType(Position InPosition, CellType InType)
	{
		SetCellType(InPosition.x, InPosition.y, InType);
	}

	// 좌표가 맵 범위 안인지 확인하는 함수
	// 런타임 값이 필요 없기 때문에 static으로 하나만 존재하게 만든다
	
	static bool IsValidPosition(int InX, int InY)
	{
		return InX >= 0 && InX < MapSize && InY >= 0 && InY < MapSize;
	}

protected:
	CellType Cells[MapSize][MapSize];
};
