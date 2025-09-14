#ifndef RECTANGLE_H
#define RECTANGLE_H
#include <utility>
#include <vector>
#include "object.h"

class Rectangle: public Object {
    int rowLen;
    int colLen;
    char ch;

  public:
    Rectangle(int rowPos, int colPos, int rowLen, int colLen, int height, int hp, int atk, bool isEnemy, bool isPlayer, bool isWall, char ch, int color);
    Rectangle(const Rectangle &other);
    void addLinkedCharacter(int rowOffset, int colOffset, char ch, int color) override;
    bool isOccupied(int row, int col) override;
    void draw(State &grid) override;
    ~Rectangle() override;
};

#endif
