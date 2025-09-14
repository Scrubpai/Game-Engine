#ifndef CHARACTER_H
#define CHARACTER_H
#include <utility>
#include <vector>
#include "object.h"

class Character: public Object {
    char ch;

  public:
    Character(int rowPos, int colPos, int height, int hp, int atk, bool isEnemy, bool isPlayer, bool isWall, char ch, int color);
    Character(const Character &other);
    void addLinkedCharacter(int rowOffset, int colOffset, char ch, int color) override;
    bool isOccupied(int row, int col) override;
    void draw(State &grid) override;
    ~Character() override;
};

#endif
