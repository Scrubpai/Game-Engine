#ifndef BITMAP_H
#define BITMAP_H
#include <vector>
#include <utility>
#include "object.h"

class Bitmap: public Object {
    std::vector<std::pair<std::pair<int, int>, std::pair<char, int>>> mp;

  public:
    Bitmap(int rowPos, int colPos, int height, int hp, int atk, bool isEnemy, bool isPlayer, bool isWall, int color);
    Bitmap(const Bitmap &other);
    bool isOccupied(int row, int pos) override;
    void addLinkedCharacter(int rowOffset, int colOffset, char ch, int color) override;
    void draw(State &grid) override;
    ~Bitmap() override;
};

#endif
