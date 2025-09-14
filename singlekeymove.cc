#include "singlekeymove.h"
using namespace std;
class InvalidAdd{};

SingleKeyMove::SingleKeyMove(int drow, int dcol, int tick, char ch): Movement{tick}, drow{drow}, dcol{dcol}, ch{ch} {}

SingleKeyMove::SingleKeyMove(const SingleKeyMove &other): Movement{other}, drow{other.drow}, dcol{other.dcol}, ch{other.ch} {}

void SingleKeyMove::addMove(Movement *mv) {
    throw InvalidAdd{};
}

void SingleKeyMove::applyMove(int &rowPos, int &colPos, int curTick, bool reverseLeft, bool reverseRight, bool reflectRow, bool reflectCol, char lastInput, char curInput) {
    if (curInput == ch && curTick % tick == 0) {
        rowPos += drow;
        colPos += dcol;
    }
}

SingleKeyMove::~SingleKeyMove() {}
