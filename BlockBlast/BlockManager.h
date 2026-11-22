#pragma once
#include "framework.h"
#include <vector>		

/// 블록 모양을 지정하는 구조체임과 동시에 임시블록판에 들어갈 5x5의 작은 블록판 구조체
struct BlockShape
{
	int widthCell;					///< 가로 칸 수 (열 개수)
	int heightCell;					///< 세로 칸 수	(행 개수)
	int smallBoardFlag[5][5];		///< 5x5 작은 블록판의 1인 칸만 블록으로 처리됨. ( 0 : 블록 없음 , 1 : 블록 있음 )
	COLORREF blockColor;			///< 블럭의 색상
};

///	블럭 구조체
struct Block
{
	int shapeIndex;					///< 블록 모양 배열의 인덱스
	int blockX, blockY;				///< 블록 좌상단 좌표 
	int useFlag;					///< 블록 사용 여부 플래그 ( 0 : 사용안함 , 1 : 사용함 )
};

class BlockManager
{
private:
	/// 블록 모양 표
	std::vector<BlockShape> shapes;

	/// 블록 모양 별 색상
	COLORREF colorOneLine, colorSquare, colorL, colorT;

	/// 임시블록판 배열
	Block blocks[3];

	/// 임시 블록판 정보 
	int panelX, panelY;			///< 임시 블록판 좌상단
	int panelW, panelH;			///< 임시 블록판 가로, 세로
	int blockCell;				///< 블록 한 칸 크기

public:
	/// 생성자
	BlockManager();

	/// GameBoardPaint에서 사용하는 임시 블록판 좌표 받기
	void panelInit(int px, int py, int pw, int ph, int cell);

	/// 임시블록판이 비어있을 시 블록 생성 해주는 함수
	void makeNewBlock();

	/// 임시블록판에 블록 그려주는 함수
	void drawBlock(HDC hdc);

	// 블록확인용 TEST
	//void debugDrawAllShapes(HDC hdc);       // 확인용, 나중에 삭제
};