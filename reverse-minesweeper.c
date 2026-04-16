#include<stdio.h>
#include<raylib.h>

typedef enum { EMPTY = 0, MINE = 1 } cell;

#define rows 9
#define columns  9

const int mineCount = 10;

const int cellWidth = 40;
const int cellHeight = 40;

const int windowWidth = rows * cellWidth;
const int windowHeight = columns * cellHeight;

const float xoffset = cellWidth/2.f - 5;
const float yoffset = cellHeight/2.f - 5;

cell board[rows][columns];




cell getCellState(int x, int y)
{
  if (x < 0 || y < 0 || x > rows || y > columns) return EMPTY;

  return board[x][y] == EMPTY ? EMPTY : MINE;
}


int countMines(int x, int y)
{

  int count = 0;
  count += getCellState(x-1,y-1);
  count += getCellState(x,y-1);
  count += getCellState(x+1,y-1);


  count += getCellState(x-1,y);
  count += getCellState(x+1,y);


  count += getCellState(x-1,y+1);
  count += getCellState(x,y+1);
  count += getCellState(x+1,y+1);

  return count;
}
const char* printableState(int x, int y) 
{

  return getCellState(x,y) == MINE ? "*" : TextFormat("%i", countMines(x,y));

}


Color getColorofCount(const char* count)
{
  switch(count[0]){
	case '0': return (Color) {0xc0, 0xc0, 0xc0, 255};
	case '1': return (Color) { 0,0,0xf6, 255};
	case '2': return (Color) { 0x02,0x7c,0x01,255 };
	case '3': return (Color) { 0xfa,0x00,0x01,255 };
	case '4': return (Color) { 0x01,0x01,0x80,255 };
	case '5': return (Color) { 0x81,0x00,0x03,255 };
	case '6': return (Color) { 0x00,0x80,0x7e, 255};
	case '7': return (Color) { 0x00,0x00,0x00,255 };
	case '8': return (Color) { 0x7a,0x7a,0x7a,255 };

	case '*': return (Color) { 0x00,0x00,0x00,255 };

	default: return (Color) { 0,0,0,0 };
  }
}


int main()
{
  InitWindow(windowWidth, windowHeight, "reverse minesweeper");

  Rectangle cellBorders[rows][columns];


  for(int r=0; r<rows; r++){
	for(int c=0; c<columns; c++){
	  board[r][c] = EMPTY;
	  cellBorders[r][c] = (Rectangle) { 
		.x = r * cellWidth,
		.y = c * cellHeight,
		.width = cellWidth,
		.height = cellHeight,
	  };
	}
  }

  Vector2 MousePos = GetMousePosition();


  while(!WindowShouldClose())
  {

	BeginDrawing();

	ClearBackground((Color) { 0xc0, 0xc0, 0xc0, 255 });

	MousePos = GetMousePosition();


	if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
	  for(int r=0; r<rows; r++){
		for(int c=0; c<columns; c++){
		  if(CheckCollisionPointRec(MousePos, cellBorders[r][c])){
			//	printf("clicked at %i %i\n", r, c);
			if(board[r][c] == EMPTY){
			  board[r][c] = MINE; 
			} else {
			  board[r][c] = EMPTY; 
			}
		  }
		}
	  }
	}

	for(int r=0; r<rows; r++){
	  for(int c=0; c<columns; c++){
		const char* count = printableState(r,c);
		DrawRectangleLinesEx(cellBorders[r][c],1.f, (Color) { 0x7f, 0x7f, 0x7f, 255 });
		DrawText(
			count,
			r*cellWidth + xoffset, c*cellHeight + yoffset,
			20.f,
			getColorofCount(count)
			);

		// Drawing again shifted to 1 pixel for increasing thickness
		DrawText(
			count,
			r*cellWidth + xoffset+1, c*cellHeight + yoffset,
			20.f,
			getColorofCount(count)
			);

	  }
	}


	EndDrawing();
  }
  CloseWindow();


  return 0;
}
