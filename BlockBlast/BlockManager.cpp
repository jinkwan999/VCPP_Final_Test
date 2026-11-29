#include "BlockManager.h"
#include "GameBoardPaint.h"      
#include <ctime>                
#include <cstdlib>               

BlockManager::BlockManager()
{
	/// 블록을 랜덤하게 불러오도록 설정
	srand((unsigned)time(NULL));       

	/// 블록 모양 별 색상
	const COLORREF colorOneLine = RGB(66, 135, 245);				///< 일자 블록
	const COLORREF colorSquare = RGB(245, 200, 66);			///< 네모 블록
	const COLORREF colorL = RGB(245, 120, 66);				///< L자 블록
	const COLORREF colorT = RGB(150, 90, 220);				///< T자 블록

	panelH = 0;
	panelW = 0;
	panelX = 0;
	panelY = 0;

	blockCell = 0;
	
	/// 드래그 상태
	dragFlag = -1;
	/// 좌상단 기준 마우스로 잡은 위치 초기화
	grabDX = 0;
	grabDY = 0;


	/// 처음에는 블록이 없는 상태 = 전부 "사용함"으로 둬서 첫 makeNewBlock이 동작하게 함
	for (int i = 0; i < 3; i++)
	{
		blocks[i].shapeIndex = 0;
		blocks[i].blockX = 0;
		blocks[i].blockY = 0;
		blocks[i].useFlag = 1;
	}


	/// 블록 모양 표
	shapes = {

		/// 일자 블록 가로
		{ 2, 1, { {1,1} },                         colorOneLine },
		{ 3, 1, { {1,1,1} },                       colorOneLine },
		{ 4, 1, { {1,1,1,1} },                     colorOneLine },
		{ 5, 1, { {1,1,1,1,1} },                   colorOneLine },

		/// 일자 블록 세로
		{ 1, 2, { {1},{1} },                       colorOneLine },
		{ 1, 3, { {1},{1},{1} },                   colorOneLine },
		{ 1, 4, { {1},{1},{1},{1} },               colorOneLine },
		{ 1, 5, { {1},{1},{1},{1},{1} },           colorOneLine },


		/// 네모 블록
		{ 2, 2, { {1,1},{1,1} },                   colorSquare },
		{ 3, 2, { {1,1,1},{1,1,1} },               colorSquare },
		{ 2, 3, { {1,1},{1,1},{1,1} },             colorSquare },
		{ 3, 3, { {1,1,1},{1,1,1},{1,1,1} },       colorSquare },
		{ 4, 4, { {1,1,1,1},{1,1,1,1},{1,1,1,1},{1,1,1,1} },       colorSquare },

		/// ㄱ자 3칸 (2x2에서 한 칸 빠짐) 4방향
		{ 2, 2, { {1,1},{1,0} },                   colorL },
		{ 2, 2, { {1,1},{0,1} },                   colorL },
		{ 2, 2, { {1,0},{1,1} },                   colorL },
		{ 2, 2, { {0,1},{1,1} },                   colorL },

		/// ㄱ자 4칸 (3칸 막대 + 끝에 1칸) 8방향
		{ 2, 3, { {1,0},{1,0},{1,1} },             colorL },
		{ 2, 3, { {0,1},{0,1},{1,1} },             colorL },
		{ 2, 3, { {1,1},{1,0},{1,0} },             colorL },
		{ 2, 3, { {1,1},{0,1},{0,1} },             colorL },
		{ 3, 2, { {1,1,1},{1,0,0} },               colorL },
		{ 3, 2, { {1,1,1},{0,0,1} },               colorL },
		{ 3, 2, { {1,0,0},{1,1,1} },               colorL },
		{ 3, 2, { {0,0,1},{1,1,1} },               colorL },

		/// ㄱ자 5칸 (3x3 모서리) 4방향
		{ 3, 3, { {1,1,1},{1,0,0},{1,0,0} },       colorL },
		{ 3, 3, { {1,1,1},{0,0,1},{0,0,1} },       colorL },
		{ 3, 3, { {1,0,0},{1,0,0},{1,1,1} },       colorL },
		{ 3, 3, { {0,0,1},{0,0,1},{1,1,1} },       colorL },

		/// T자 1칸 4방향	
		{ 3, 2, { {1,1,1},{0,1,0} },               colorT },
		{ 3, 2, { {0,1,0},{1,1,1} },               colorT },
		{ 2, 3, { {1,0},{1,1},{1,0} },             colorT },
		{ 2, 3, { {0,1},{1,1},{0,1} },             colorT },

		/// T자 2칸 4방향	
		{ 3, 3, { {1,1,1},{0,1,0},{0,1,0} },       colorT },
		{ 3, 3, { {0,1,0},{0,1,0},{1,1,1} },       colorT },
		{ 3, 3, { {1,0,0},{1,1,1},{1,0,0} },       colorT },
		{ 3, 3, { {0,0,1},{1,1,1},{0,0,1} },       colorT },


	};
}

/// GameBoardPaint에서 사용하는 임시 블록판 좌표 받기
void BlockManager::panelInit(int px, int py, int pw, int ph, int cell)
{
	panelX = px;
	panelY = py;
	panelW = pw;
	panelH = ph;
	blockCell = cell;
}

/// 임시블록판이 비어있을 시 블록 생성 해주는 함수
void BlockManager::makeNewBlock()
{
	/// 아직 안 놓은 블록이 하나라도 있으면 새로 만들지 않음
	for (int i = 0; i < 3; i++)
		if (blocks[i].useFlag == 0)
			return;

	int slotW = panelW / 3;                         // 임시 블록판 3등분 한 칸의 가로

	for (int i = 0; i < 3; i++)
	{
		int idx = rand() % (int)shapes.size();
		const BlockShape& s = shapes[idx];

		/// 이 블록의 실제 가로 픽셀
		int blockW = s.widthCell * blockCell;      
		/// 이 블록의 실제 세로 픽셀
		int blockH = s.heightCell * blockCell;      

		blocks[i].shapeIndex = idx;
		blocks[i].useFlag = 0;
		/// 칸 안에서 가로 중앙
		blocks[i].blockX = panelX + slotW * i + (slotW - blockW) / 2;   
		/// 칸 안에서 세로 중앙
		blocks[i].blockY = panelY + (panelH - blockH) / 2;  

		/// 임시블록판의 원래 위치
		blocks[i].homeX = blocks[i].blockX;
		blocks[i].homeY = blocks[i].blockY;
	}
}

/// 임시블록판에 블록 그려주는 함수
void BlockManager::drawBlock(HDC hdc)
{
	for (int i = 0; i < 3; i++)
		if (blocks[i].useFlag == 0 && i != dragFlag)
			drawOneBlock(hdc, blocks[i]);

	if (dragFlag != -1)
		drawOneBlock(hdc, blocks[dragFlag]);		///< 잡고 있는 블록은 마지막에
}

bool BlockManager::beginDrag(int mx, int my)
{
	for (int i = 0; i < 3; i++)
	{
		if (blocks[i].useFlag == 1) continue;

		const BlockShape& s = shapes[blocks[i].shapeIndex];

		int dx = mx - blocks[i].blockX;			///< 블록 좌상단 기준 마우스 위치
		int dy = my - blocks[i].blockY;
		if (dx < 0 || dy < 0) continue;			///< 음수 나눗셈 방지

		int c = dx / blockCell;					///< 몇 번째 칸을 눌렀는지
		int r = dy / blockCell;
		if (c >= s.widthCell || r >= s.heightCell) continue;
		if (s.smallBoardFlag[r][c] == 0) continue;	///< 블록이 없는 칸(ㄱ자의 빈 모서리 등)

		dragFlag = i;
		grabDX = dx;
		grabDY = dy;
		return true;
	}
	return false;
}

void BlockManager::dragMove(int mx, int my)
{
	if (dragFlag == -1) return;

	blocks[dragFlag].blockX = mx - grabDX;
	blocks[dragFlag].blockY = my - grabDY;
}

bool BlockManager::canPlace(const BlockShape& s, int row, int col,
	const gameBoardPaint& board) const
{
	for (int r = 0; r < s.heightCell; r++)
		for (int c = 0; c < s.widthCell; c++)
			if (s.smallBoardFlag[r][c] == 1 && !board.isCellEmpty(row + r, col + c))
				return false;		///< 판 밖이거나 이미 채워진 칸
	return true;
}

int BlockManager::endDrag(gameBoardPaint& board)
{
	if (dragFlag == -1) return 0;

	Block& b = blocks[dragFlag];
	const BlockShape& s = shapes[b.shapeIndex];

	int row, col;
	int placed = 0;							// 놓은 칸 수

	if (board.pointToCell(b.blockX, b.blockY, row, col) && canPlace(s, row, col, board))
	{
		for (int r = 0; r < s.heightCell; r++)
			for (int c = 0; c < s.widthCell; c++)
				if (s.smallBoardFlag[r][c] == 1)
				{
					board.setCell(row + r, col + c, s.blockColor);
					placed++;
				}

		b.useFlag = 1;
	}
	else
	{
		b.blockX = b.homeX;
		b.blockY = b.homeY;
	}

	dragFlag = -1;
	return placed;
}

void BlockManager::drawOneBlock(HDC hdc, const Block& b)
{
	const BlockShape& s = shapes[b.shapeIndex];

	HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	HPEN osPen = (HPEN)SelectObject(hdc, pen);
	HBRUSH br = CreateSolidBrush(s.blockColor);
	HBRUSH osBr = (HBRUSH)SelectObject(hdc, br);

	for (int r = 0; r < s.heightCell; r++)
		for (int c = 0; c < s.widthCell; c++)
			if (s.smallBoardFlag[r][c] == 1)
			{
				int left = b.blockX + c * blockCell;
				int top = b.blockY + r * blockCell;
				Rectangle(hdc, left, top, left + blockCell, top + blockCell);
			}

	SelectObject(hdc, osBr);
	DeleteObject(br);
	SelectObject(hdc, osPen);
	DeleteObject(pen);
}

/// 남은 블록 중 하나라도 게임판에 놓을 수 있으면 false, 하나도 못 놓으면 true
bool BlockManager::isGameOver(const gameBoardPaint& board) const
{
	bool hasBlock = false;

	for (int i = 0; i < 3; i++)
	{
		if (blocks[i].useFlag == 1) continue;			// 이미 놓은 블록은 검사하지 않음

		hasBlock = true;
		const BlockShape& s = shapes[blocks[i].shapeIndex];

		for (int row = 0; row < 10; row++)
			for (int col = 0; col < 10; col++)
				if (canPlace(s, row, col, board))
					return false;						// 한 군데라도 놓을 수 있음 → 계속 진행
	}

	return hasBlock;		// 남은 블록이 있는데 전부 못 놓았을 때만 true
}

/// 게임 오버 시 임시블록판 초기화
void BlockManager::reset()
{
	dragFlag = -1;
	grabDX = 0;
	grabDY = 0;

	for (int i = 0; i < 3; i++)
		blocks[i].useFlag = 1;		// 전부 "사용함"으로 둬야 makeNewBlock이 새로 만들어줌

	makeNewBlock();
}

// 블록 확인용 TEST
//void BlockManager::debugDrawAllShapes(HDC hdc)
//{
//	const int cell = 14;                 // 미리보기용 작은 칸 크기
//	const int slotW = 6 * cell + 10;      // 모양 하나가 차지하는 가로
//	const int slotH = 6 * cell + 20;      // 모양 하나가 차지하는 세로
//	const int perRow = 7;                  // 한 줄에 몇 개씩
//
//	for (int i = 0; i < (int)shapes.size(); i++)
//	{
//		const int cell = 14;                  // 미리보기용 작은 칸 크기
//		const int slotW = 6 * cell + 10;       // 모양 하나가 차지하는 가로
//		const int slotH = 6 * cell + 20;       // 모양 하나가 차지하는 세로
//		const int perRow = 7;                   // 한 줄에 몇 개씩
//
//		for (int i = 0; i < (int)shapes.size(); i++)
//		{
//			const BlockShape& s = shapes[i];
//			int ox = 10 + (i % perRow) * slotW;
//			int oy = 10 + (i / perRow) * slotH;
//
//			/// 번호와 가로x세로 표시
//			WCHAR buf[32];
//			wsprintf(buf, L"%d (%dx%d)", i, s.widthCell, s.heightCell);
//			TextOut(hdc, ox, oy, buf, lstrlen(buf));
//
//			/// 마스크가 1인 칸만 색칠
//			HBRUSH br = CreateSolidBrush(s.blockColor);
//			for (int r = 0; r < s.heightCell; r++)
//				for (int c = 0; c < s.widthCell; c++)
//					if (s.smallBoardFlag[r][c] == 1)
//					{
//						RECT rc = { ox + c * cell,           oy + 20 + r * cell,
//									ox + (c + 1) * cell - 1, oy + 20 + (r + 1) * cell - 1 };
//						FillRect(hdc, &rc, br);
//					}
//			DeleteObject(br);
//		}
//	}
//}