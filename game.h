#ifndef GAME_H
#define GAME_H

void playGame(int* board, int size, int maxScore);

// Board functions
void restartGame(int* board, int size, int* score);
void randomPlacment(int* board, int size);


// Move functions
void removRowZeroFromArr(int* rowBoardPtr, int size, int dir, int* movable);
void removeColZeroFromArr(int* colBoardPtr, int size, int dir, int* movable);
int mergeRowArr(int* rowBoardPtr, int size, int dir, int mergeDup, int* score, int* movable, int* gotToMaxScore, int maxScore);
int mergeColArr(int* colBoardPtr, int size, int dir, int mergeDup, int* score, int* movable, int* gotToMaxScore, int maxScore);
void goRightOrLeft(int* board, int size, int dir, int* score, int* movable, int* gotToMaxScore, int maxScore);
void goUpOrDown(int* board, int size, int dir, int* score, int* movable, int* gotToMaxScore, int maxScore);
int checkIfCanMove(int* board, int size, int* score, int* movable,int* gotToMaxScore);
void checkIfGotToMaxScore(int mergeScore, int* gotToMaxScore, int maxScore);
void updateBestScore(int* gameCurrentMaxScore, int* bestScoreGame);

// Validation functions
int checkIfTheBoradWithSpace(const int* board, int size, int score);

#endif // GAME_H
