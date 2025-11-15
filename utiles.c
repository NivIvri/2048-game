#include <stdio.h>
#include <stdlib.h>
#include "utiles.h"

//restarts board to 0.
void restartBoard(int* board, int size_of_board) {

	for (int i = 0; i < size_of_board; i++) {
		for (int j = 0; j < size_of_board; j++) {
			*(board + i * size_of_board + j) = 0;
		}
	}

}

// returns the random number to put in the random placment on the board;
int randomNumber() {
	float randomNumber = (float)rand() / RAND_MAX; //Number between 0-1;
	return (randomNumber <= 0.7) ? 2 : 4;
}



//This func prints the menu of the game.
void printMenu() {
    printf("Please choose one of the following options:\n");
    printf("N/n - New Game\n");
    printf("R/r - Move Right\n");
    printf("L/l - Move Left\n");
    printf("U/u - Move Up\n");
    printf("D/d - Move Down\n");
    printf("E/e - Exit\n");
}

/*This func main rolle is to print the board game.
Also this func prints the score and the best score of the game.*/
void printBoardAndScores(const int* board, int size_of_board, int score, int bestScoreGame) {
	printf("Score: %d  Best score: %d\n", score, bestScoreGame);
	printline(size_of_board * 8 + (size_of_board + 1));
	for (int i = 0; i < size_of_board; i++) {
		for (int j = 0; j < size_of_board; j++) {
			printf("| ");
			if (*(board + i * size_of_board + j))
				printf("  %4d ", *(board + size_of_board * i + j));
			else printf("       ");
		}
		printf("| ");
		printline(size_of_board * 8 + (size_of_board + 1));
	}
}



//prints '-'.
void  printline(int size) {
    printf("\n");
    for (int k = 0; k < size; k++) putchar('-');
    printf("\n");
}


