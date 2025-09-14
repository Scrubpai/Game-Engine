#ifndef CONTINUOUSKEYMOVE_H
#define CONTINUOUSKEYMOVE_H
#include "movement.h"

class ContinuousKeyMove: public Movement {
    int drow;
    int dcol;
    char ch;

  public:
    ContinuousKeyMove(int drow, int dcol, int tick, char ch);
    ContinuousKeyMove(const ContinuousKeyMove &other);
    void addMove(Movement *mv) override;
    void applyMove(int &rowPos, int &colPos, int curTick, bool reverseLeft, bool reverseRight, bool reflectRow, bool reflectCol, char lastInput, char curInput) override;
    ~ContinuousKeyMove() override;
};

#endif
