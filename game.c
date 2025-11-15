#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <ctype.h>
#include "utiles.h"
#include "game.h"


#define MAX_SIZE 7


/*This function generates a random row and column number, checks the corresponding position,
and decides whether to place the value in that position or generate a new location.*/
void randomPlacment(int* board, int size) {

	int found = 0;

	do
	{
		int randomRow = rand() % size;
		int randomCol = rand() % size;

		int index = randomRow * size + randomCol;

		if (*(board + index) == 0) {
			*(board + index) = randomNumber();
			found = 1;
		}

	} while (!found);

}

//update the best score of a number of games.
void updateBestScore(int* gameCurrentMaxScore, int* bestScoreGame) {
    if (*gameCurrentMaxScore > *bestScoreGame) {
        *bestScoreGame = *gameCurrentMaxScore;
    }
    
}

//check if user got to the max score.
void checkIfGotToMaxScore(int mergeScore, int* gotToMaxScore, int maxScore) {
	if (mergeScore == maxScore) {
		*gotToMaxScore = 1;
	}
}



//restarts board to start values, and add random number in random place.
void restartGame(int* board, int size_of_board, int* score) {
	*score = 0;
	restartBoard(board, size_of_board);
	randomPlacment(board, size_of_board);
	randomPlacment(board, size_of_board);
}



/* This function checks if any valid moves are possible on the current game board.
It iterates over all rows and columns to determine if a merge or movement is possible.
Returns:
//   - 1 (true) if at least one valid move is possible (merge or shift).
//   - 0 (false) if no moves are possible.*/
int checkIfCanMove(int* board, int size, int* score, int* movable, int* gotToMaxScore) {
	for (int i = 0; i < size; i++) {
		int* rowBoardPtr = board + i * size;
		if (mergeRowArr(rowBoardPtr, size, 1, 0, score, movable, gotToMaxScore, 0) || mergeRowArr(rowBoardPtr, size, -1, 0, score, movable, gotToMaxScore, 0))
			return 1;
	}

	for (int col = 0; col < size; col++) {
		int* colBoardPtr = board + col;
		if (mergeColArr(colBoardPtr, size, 1, 0, score, movable, gotToMaxScore, 0) || mergeColArr(colBoardPtr, size, -1, 0, score, movable, gotToMaxScore, 0))
			return 1;
	}

	return 0;
}

// This function checks if there is at least one empty space on the game board.
int  checkIfTheBoradWithSpace(const int* board, int size, int score) {
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			//check if there is free item
			if (!*(board + i * size + j))
				return 1;
		}
	}
	return 0;
}


//The function removes zeros from a single row of a matrix,
//shifting all non-zero values either left or right depending on the specified direction (dir).
void removRowZeroFromArr(int* rowBoardPtr, int size, int dir, int* movable) {
	if (dir == -1) {  // If the direction is -1 (right-to-left), set the pointer to the last element of the row
		rowBoardPtr = rowBoardPtr + size - 1;
	}
	int* ptr1 = rowBoardPtr;
	int idxPtr1 = 0;
	int idxPtr2 = 0;

	while (idxPtr1 < size && idxPtr2 < size) {
		if (*ptr1 == 0) {
			int* ptr2 = ptr1 + dir;// Pointer to the next element to check
			idxPtr2 = idxPtr1 + 1;

			while (idxPtr2 < size && *ptr2 == 0) {
				ptr2 = ptr2 + dir; // Move ptr2 until a non-zero element is found or the end of the row is reached
				idxPtr2++;
			}

			if (idxPtr2 < size) {
				*movable = 1;
				*ptr1 = *ptr2;// If a non-zero element is found, swap it with the zero
				*ptr2 = 0;
			}
		}
		ptr1 = ptr1 + dir;
		idxPtr1++;
	}
}

//The function removes zeros from a single column of a matrix,
//shifting all non-zero values either upwards or downwards depending on the specified direction (dir).
void removeColZeroFromArr(int* colBoardPtr, int size, int dir, int* movable) {
	if (dir == -1) {
		colBoardPtr = colBoardPtr + size * (size - 1);// Set colBoardPtr to the last row of the column.
	}
	int* ptr1 = colBoardPtr;
	int idxPtr1 = 0;
	int idxPtr2 = 0;

	while (idxPtr1 < size && idxPtr2 < size) {
		if (*ptr1 == 0) {
			int* ptr2 = ptr1 + (size * dir);
			int idxPtr2 = idxPtr1 + 1;

			while (idxPtr2 < size && *ptr2 == 0) {
				ptr2 = ptr2 + (size * dir);
				idxPtr2++;
			}

			if (idxPtr2 < size) {
				*movable = 1;
				*ptr1 = *ptr2;
				*ptr2 = 0;
			}
		}
		ptr1 = ptr1 + (size * dir);
		idxPtr1++;
	}
}

//This function merges adjacent equal values in a single row.
//After a merge, the function exits immediately to prevent multiple merges of the same value in a single step.
int mergeRowArr(int* rowBoardPtr, int size, int dir, int mergeDup, int* score, int* movable, int* gotToMaxScore, int maxScore) {
	if (dir == -1) {
		rowBoardPtr = rowBoardPtr + size - 1;
	}
	int i = 0;
	while (i < size - 1) {
		if (*rowBoardPtr != 0) {
			if (*rowBoardPtr == *(rowBoardPtr + dir))
			{
				if (mergeDup) {// If merging is allowed (mergeDup flag is set)
					*movable = 1;
					*rowBoardPtr = 0;
					*(rowBoardPtr + dir) *= 2;
					checkIfGotToMaxScore(*(rowBoardPtr + dir), gotToMaxScore, maxScore);
					*score = *score + *(rowBoardPtr + dir);
				}
				return 1;
			}
		}
		i++;
		rowBoardPtr = rowBoardPtr + dir;
	}

	return 0;
}

//This function merges adjacent equal values in a single column.
//After a merge, the function exits immediately to prevent multiple merges of the same value in a single step.
int mergeColArr(int* colBoardPtr, int size, int dir, int mergeDup, int* score, int* movable, int* gotToMaxScore, int maxScore) {
	if (dir == -1) {
		colBoardPtr = colBoardPtr + size * (size - 1);// Set ptr1 to the last row of the column.
	}
	int i = 0;
	while (i < size - 1) {
		if (*colBoardPtr != 0) {
			if (*colBoardPtr == *(colBoardPtr + (size * dir)))
			{
				if (mergeDup) {// If merging is allowed (mergeDup flag is set)
					*movable = 1;
					*colBoardPtr = 0;
					*(colBoardPtr + (size * dir)) *= 2;
					checkIfGotToMaxScore(*(colBoardPtr + (size * dir)), gotToMaxScore, maxScore);

					*score = *score + *(colBoardPtr + (size * dir));
				}
				return 1;
			}
		}
		i++;
		colBoardPtr = colBoardPtr + (size * dir);
	}

	return 0;

}

// This function handles moving rows of the game board to the left or right, based on the user's choice.
void goRightOrLeft(int* board, int size, int dir, int* score, int* movable, int* gotToMaxScore, int maxScore) {
	*movable = 0;
	for (int i = 0; i < size; i++) {
		int* rowBoardPtr = board + i * size;
		removRowZeroFromArr(rowBoardPtr, size, dir, movable);
		mergeRowArr(rowBoardPtr, size, dir, 1, score, movable, gotToMaxScore, maxScore);
		removRowZeroFromArr(rowBoardPtr, size, dir, movable);
	}
	if (*movable)
		randomPlacment(board, size);
}

// This function handles moving coloms of the game board Up or Down, based on the user's choice.
void goUpOrDown(int* board, int size, int dir, int* score, int* movable, int* gotToMaxScore, int maxScore) {
	*movable = 0;
	for (int col = 0; col < size; col++) {
		int* colBoardPtr = board + col;
		removeColZeroFromArr(colBoardPtr, size, dir, movable);
		mergeColArr(colBoardPtr, size, dir, 1, score, movable, gotToMaxScore, maxScore);
		removeColZeroFromArr(colBoardPtr, size, dir, movable);
	}

	if (*movable)
		randomPlacment(board, size);
}



void playGame(int* board, int size, int maxScore) {
	int exit = 0;
	int score = 0;
	int pressStartGame = 0;
	int bestScoreGame = 0;
	int movable = 0;
	int gotToMaxScore = 0;
	restartBoard( board, size); 

	while (!exit) {
		char ch;

		if (gotToMaxScore && pressStartGame) {
			pressStartGame = 0;
			printf("You won %d!-Ending Game.\n", maxScore);

		}
		printBoardAndScores(board, size, score, bestScoreGame);
		printMenu();

		scanf(" %c", &ch);
		ch = tolower(ch);


		switch (ch) {
		case 'n':
			printf("Starting a new game...\n");
			restartGame(board, size, &score);
			if (!pressStartGame) {
				pressStartGame = 1;
				gotToMaxScore = 0;
			}
			break;

		case 'r':
			if (pressStartGame) {
				if (!gotToMaxScore) {
					goRightOrLeft(board, size, -1, &score, &movable, &gotToMaxScore, maxScore);
					if (!movable) {
						printf("No moves possible in this direction. Try another direction.\n");
					}
				}
			}
			else
				printf("Need to start the game first - 'N/n'.\n");
			break;

		case 'l':
			if (pressStartGame) {
				if (!gotToMaxScore) {
					goRightOrLeft(board, size, 1, &score, &movable, &gotToMaxScore, maxScore);
					if (!movable) {
						printf("No moves possible in this direction. Try another direction.\n");
					}
				}
			}
			else
				printf("Need to start the game first - 'N/n'.\n");
			break;

		case 'u':
			if (pressStartGame) {
				if (!gotToMaxScore) {
					goUpOrDown(board, size, 1, &score, &movable, &gotToMaxScore, maxScore);
					if (!movable) {
						printf("No moves possible in this direction. Try another direction.\n");
					}
				}
			}
			else
				printf("Need to start the game first - 'N/n'.\n");
			break;

		case 'd':
			if (pressStartGame) {
				if (!gotToMaxScore) {
					goUpOrDown(board, size, -1, &score, &movable, &gotToMaxScore, maxScore);
					if (!movable) {
						printf("No moves possible in this direction. Try another direction.\n");
					}
				}
			}
			else
				printf("Need to start the game first - 'N/n'.\n");
			break;

		case 'e':
			printf("Exiting the game. Your final score is %d. Best score is %d.\n", score, bestScoreGame);
			exit = 1;
			break;

		default:
				printf("Invalid input. Please try again.\n");
			break;
		}

		updateBestScore(&score, &bestScoreGame);

		if (pressStartGame & !gotToMaxScore) {
			if (!checkIfTheBoradWithSpace(board, size, score) && !checkIfCanMove(board, size, &score, &movable, &gotToMaxScore)) {
				printf("No more moves possible. Game over!\n");
				pressStartGame = 0;
			}
		}
	}
}
