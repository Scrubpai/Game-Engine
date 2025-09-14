#include "rectangle.h"
using namespace std;
class InvalidLink{};

Rectangle::Rectangle(int rowPos, int colPos, int rowLen, int colLen, int height, int hp, int atk, bool isEnemy, bool isPlayer, bool isWall, char ch, int color): Object{rowPos, colPos, height, hp, atk, isEnemy, isPlayer, isWall, color}, rowLen{rowLen}, colLen{colLen}, ch{ch} {}

Rectangle::Rectangle(const Rectangle &other): Object{other}, rowLen{other.rowLen}, colLen{other.colLen}, ch{other.ch} {}

void Rectangle::addLinkedCharacter(int rowOffset, int colOffset, char ch, int color) {
    throw InvalidLink{};
}

bool Rectangle::isOccupied(int row, int col) {
    if (row >= rowPos && row <= rowPos + rowLen - 1 && col >= colPos && col <= colPos + colLen - 1) return true;
    return false;
}

void Rectangle::draw(State &grid) {
    if (hp <= 0) return;
    for (int r=rowPos; r<=rowPos+rowLen-1; ++r) {
        for (int c=colPos; c<=colPos+colLen-1; ++c) {
            grid.update(r, c, height, ch, color);
        }
    }
}

Rectangle::~Rectangle() {
    for (auto &mv : movements) delete mv;
    for (auto &sp : spawner) delete sp.first;
}
