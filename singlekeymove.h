#ifndef SINGLEKEYMOVE_H
#define SINGLEKEYMOVE_H
#include "movement.h"

class SingleKeyMove: public Movement {
    int drow;
    int dcol;
    char ch;

  public:
    SingleKeyMove(int drow, int dcol, int tick, char ch);
    SingleKeyMove(const SingleKeyMove &other);
    void addMove(Movement *mv) override;
    void applyMove(int &rowPos, int &colPos, int curTick, bool reverseLeft, bool reverseRight, bool reflectRow, bool reflectCol, char lastInput, char curInput) override;
    ~SingleKeyMove() override;
};

#endif
