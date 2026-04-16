all: reverse-minesweeper.c
	gcc reverse-minesweeper.c  -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o reverse
