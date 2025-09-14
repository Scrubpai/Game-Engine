#ifndef MOVEMENT_H
#define MOVEMENT_H

class Movement {
  protected:
    int tick;

  public:
    Movement(int tick);
    Movement(const Movement &other);
    virtual void addMove(Movement *mv) = 0;
    virtual void applyMove(int &rowPos, int &colPos, int curTick, bool reverseLeft, bool reverseRight, bool reflectRow, bool reflectCol, char lastInput, char curInput) = 0;
    virtual ~Movement() {}
};

#endif
