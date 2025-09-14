#ifndef SEQUENCEMOVE_H
#define SEQUENCEMOVE_H
#include "movement.h"
#include <vector>

class SequenceMove: public Movement {
    std::vector<Movement*> sequence;

  public:
    SequenceMove(int tick);
    SequenceMove(const SequenceMove &other);
    void addMove(Movement *mv) override;
    void applyMove(int &rowPos, int &colPos, int curTick, bool reverseLeft, bool reverseRight, bool reflectRow, bool reflectCol, char lastInput, char curInput) override;
    ~SequenceMove() override;
};

#endif
