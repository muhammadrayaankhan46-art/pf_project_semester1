
// Rush Hour - study example for the supplied util.h and util.cpp.
// Start reading at main(). The keys call startGame(), moveTaxi() and
// useSpace(). Timer() moves the cars. GameDisplay() draws the result.

#include "util.h"
#include <fstream>
using namespace std;

// A square has one number. The first row is 0 to 19, the next is 20 to 39.
// Divide by 20 to get the row, or use % 20 to get the column.
const int N = 20, CELLS = N * N;
const int ROAD = 0, BUILDING = 1, TREE = 2, BOX = 3, PERSON = 4;
int *board;                         // Created in main with new[].
int taxi, destination, score, trips;
bool yellow, autoDrive, won;
string player, message;

const int MENU = 0, NAME_ENTRY = 1, PLAY = 2, SCORES = 3, RESULT = 4;
int page = MENU;
int endTime, nextCar, nextTaxi, carDelay, messageUntil;
int held = -1, queued = -1, lastDir = -1;

// Car number i uses the same index in both arrays.
int car[CELLS], direction[CELLS], carCount;
int order[CELLS], previousCell[CELLS];   // Used to find connected roads.
string names[5];
int points[5], records = 0;
