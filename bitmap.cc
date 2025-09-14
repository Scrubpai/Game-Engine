#include "bitmap.h"
using namespace std;

Bitmap::Bitmap(int rowPos, int colPos, int height, int hp, int atk, bool isEnemy, bool isPlayer, bool isWall, int color): Object{rowPos, colPos, height, hp, atk, isEnemy, isPlayer, isWall, color}, mp{} {}

Bitmap::Bitmap(const Bitmap &other): Object{other}, mp{other.mp} {}

bool Bitmap::isOccupied(int row, int col) {
    for (auto &p : mp) {
        int r = rowPos + p.first.first;
        int c = colPos + p.first.second;
        if (r == row && c == col) return true;
    }
    return false;
}

void Bitmap::addLinkedCharacter(int rowOffset, int colOffset, char ch, int color) {
    pair<pair<int, int>, pair<char, int>> val = make_pair(make_pair(rowOffset, colOffset), make_pair(ch, color));
    mp.push_back(val);
}

void Bitmap::draw(State &grid) {
    if (hp <= 0) return;
    for (auto &p : mp) {
        int rowOffset = p.first.first;
        int colOffset = p.first.second;
        int clr = p.second.second;
        char ch = p.second.first;
        int rowValue = rowPos + rowOffset;
        int colValue = colPos + colOffset;
        grid.update(rowValue, colValue, height, ch, clr);
    }
}

Bitmap::~Bitmap() {
    for (auto &mv : movements) delete mv;
    for (auto &sp : spawner) delete sp.first;
}
