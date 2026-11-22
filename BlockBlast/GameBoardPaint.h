#pragma once
#include "framework.h"


/// 게임판의 각 칸 구조체
struct Cell
{
	RECT cellRect;			///< 칸 좌표
	int cellFlag;			///< 0 : 비어있음 , 1 : 채워짐
	COLORREF cellColor;		///< 기본색 검정색
};

/// 게임판 클래스
class gameBoardPaint
{
private:
	/// 화면 좌상단 좌표 변수
	int screenX;			///< 좌상단 x
	int screenY;			///< 좌상단 y

	/// 점수 계산용 변수
	int score;

	/// 게임판 설정
	int boardX;				///< 좌상단 x좌표
	int boardY;				///< 좌상단 y 좌표
	int cellSize;			///< 1x1 사이즈 크기
	int boardSize;			///< 보드의 총 크기

	/// 임시 블록판 설정
	int tempX;				///< 좌상단 x
	int tempY;				///< 좌상단 y 좌표
	int tempWidth;			///< 우하단 x
	int tempHeight;			///< 우하단 y

	/// 게임판 RECT 배열 
	Cell cell[10][10];		///< 10x10의 각 칸의 좌표를 가질 RECT 배열

public:

	/// 생성자
	gameBoardPaint();

	/// 게임판 생성 함수
	/// 전체 틀, 게임판, 임시블록판을 출력한다.
	void BoardPaint(HDC hdc);

	/// cell 배열 getter
	const Cell(*getCell() const)[10];

	/// cellFlag 변수 setter
	void setCellFlag(int row, int col, int flag);

	/// cellColor 변수 setter
	void setCellColor(int row, int col,int r,int g, int b);

	/// 임시 블록판 정보 getter (BlockManager의 panelInit에 전달용)
	int getTempX();
	int getTempY();
	int getTempWidth();
	int getTempHeight();

	/// 게임판 칸 크기 getter
	int getCellSize();
};