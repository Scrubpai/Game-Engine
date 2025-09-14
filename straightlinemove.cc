#include "straightlinemove.h"
using namespace std;
class InvalidAdd{};

StraightLineMove::StraightLineMove(int drow, int dcol, int tick): Movement{tick}, drow{drow}, dcol{dcol} {}

StraightLineMove::StraightLineMove(const StraightLineMove &other): Movement{other}, drow{other.drow}, dcol{other.dcol} {}

void StraightLineMove::addMove(Movement *mv) {
    throw InvalidAdd{};
}

void StraightLineMove::applyMove(int &rowPos, int &colPos, int curTick, bool reverseLeft, bool reverseRight, bool reflectRow, bool reflectCol, char lastInput, char curInput) {
    if (curTick % tick != 0) return;
    if (reverseLeft || reverseRight) {
        if (reverseRight) {
            rowPos -= drow;
            colPos += dcol;
        } else  {
            rowPos -= drow;
            colPos -= dcol;
        }
    } else {
        if (!reflectRow && !reflectCol) {
            rowPos += drow;
            colPos += dcol;
        } else if (reflectRow && !reflectCol) {
            rowPos -= drow;
            colPos += dcol;
        } else if (!reflectRow && reflectCol) {
            rowPos += drow;
            colPos -= dcol;
        } else { // reflectRow && reflectCol
            rowPos -= drow;
            colPos -= dcol;
        }
    }
}

StraightLineMove::~StraightLineMove() {}
