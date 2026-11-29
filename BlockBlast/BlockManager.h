#pragma once
#include "framework.h"
#include <vector>		
#include "GameBoardPaint.h"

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
	int homeX, homeY;				///< 임시 블록판의 원래 자리
	int useFlag;					///< 블록 사용 여부 플래그 ( 0 : 사용안함 , 1 : 사용함 )
};
class gameBoardPaint;       // 임시 실험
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

	/// 드래그 상태
	int dragFlag;					///< 잡고 있는 블록 번호 (-1: 안 잡음)
	int grabDX, grabDY;				///< 블록 좌상단 기준 마우스로 잡은 위치

	/// shape를 게임판 (row, col)에 좌상단을 맞춰 놓을 수 있는지
	bool canPlace(const BlockShape& s, int row, int col, const gameBoardPaint& board) const;

	/// 블록 하나 그리기
	void drawOneBlock(HDC hdc, const Block& b);

public:
	/// 생성자
	BlockManager();

	/// GameBoardPaint에서 사용하는 임시 블록판 좌표 받기
	void panelInit(int px, int py, int pw, int ph, int cell);

	/// 임시블록판이 비어있을 시 블록 생성 해주는 함수
	void makeNewBlock();

	/// 임시블록판에 블록 그려주는 함수
	void drawBlock(HDC hdc);

	/// 마우스로 블록 잡기 (잡았으면 true)
	bool beginDrag(int mx, int my);

	/// 잡은 블록 따라 움직이기
	void dragMove(int mx, int my);
	///  놓았으면 true, 원래 자리로 돌아가면 false
	int endDrag(gameBoardPaint& board);		// 놓은 칸 수 (못 놓았으면 0)

	bool isDragging() const { return dragFlag != -1; }

	/// 남은 블록 중 하나라도 게임판에 놓을 수 있으면 false, 하나도 못 놓으면 true
	bool isGameOver(const gameBoardPaint& board) const;

	/// 드래그 상태 초기화하고 블록 3개 새로 뽑기
	void reset();

	// 블록확인용 TEST
	//void debugDrawAllShapes(HDC hdc);       // 확인용, 나중에 삭제
};

