#ifndef STRAIGHTLINEMOVE_H
#define STRAIGHTLINEMOVE_H
#include "movement.h"

class StraightLineMove: public Movement {
    int drow;
    int dcol;

  public:
    StraightLineMove(int drow, int dcol, int tick);
    StraightLineMove(const StraightLineMove &other);
    void addMove(Movement *mv) override;
    void applyMove(int &rowPos, int &colPos, int curTick, bool reverseLeft, bool reverseRight, bool reflectRow, bool reflectCol, char lastInput, char curInput) override;
    ~StraightLineMove() override;
};

#endif
