#include "continuouskeymove.h"
using namespace std;
class InvalidAdd{};

ContinuousKeyMove::ContinuousKeyMove(int drow, int dcol, int tick, char ch): Movement{tick}, drow{drow}, dcol{dcol}, ch{ch} {}

ContinuousKeyMove::ContinuousKeyMove(const ContinuousKeyMove &other): Movement{other}, drow{other.drow}, dcol{other.dcol}, ch{other.ch} {}

void ContinuousKeyMove::addMove(Movement *mv) {
    throw InvalidAdd{};
}

void ContinuousKeyMove::applyMove(int &rowPos, int &colPos, int curTick, bool reverseLeft, bool reverseRight, bool reflectRow, bool reflectCol, char lastInput, char curInput) {
    if (lastInput == ch && curTick % tick == 0) {
        rowPos += drow;
        colPos += dcol;
    }
}

ContinuousKeyMove::~ContinuousKeyMove() {}
