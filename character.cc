#include "character.h"
using namespace std;
class InvalidLink{};

Character::Character(int rowPos, int colPos, int height, int hp, int atk, bool isEnemy, bool isPlayer, bool isWall, char ch, int color): Object{rowPos, colPos, height, hp, atk, isEnemy, isPlayer, isWall, color}, ch{ch} {}

Character::Character(const Character &other): Object{other}, ch{other.ch} {}

void Character::addLinkedCharacter(int rowOffset, int colOffset, char ch, int color) {
    throw InvalidLink{};
}

bool Character::isOccupied(int row, int col) {
    if (rowPos == row && colPos == col) return true;
    return false;
}

void Character::draw(State &grid) {
    if (hp <= 0) return;
    grid.update(rowPos, colPos, height, ch, color);
}

Character::~Character() {
    for (auto &mv : movements) delete mv;
    for (auto &sp : spawner) delete sp.first;
}
