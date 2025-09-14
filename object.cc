#include "object.h"
#include "straightlinemove.h"
#include "singlekeymove.h"
#include "continuouskeymove.h"
#include "sequencemove.h"
using namespace std;

const int GAME_ROWS = 22;
const int COLUMNS = 80;

Object::Object(int rowPos, int colPos, int height, int hp, int atk, bool isEnemy, bool isPlayer, bool isWall, int color): rowPos{rowPos}, colPos{colPos}, prevRowPos{rowPos}, prevColPos{colPos}, height{height}, hp{hp}, atk{atk}, isEnemy{isEnemy}, isPlayer{isPlayer}, isWall{isWall}, reflectRow{false}, reflectCol{false}, reverseRight{false}, reverseLeft{false}, despawnTicks{0}, color{color}, movements{}, spawner{} {}

Object::Object(const Object &other): rowPos{other.rowPos}, colPos{other.colPos}, prevRowPos{other.prevRowPos}, prevColPos{other.prevColPos}, height{other.height}, hp{other.hp}, atk{other.atk}, isEnemy{other.isEnemy}, isPlayer{other.isPlayer}, isWall{other.isWall}, reflectRow{other.reflectRow}, reflectCol{other.reflectCol}, reverseRight{other.reverseRight}, reverseLeft{other.reverseLeft}, despawnTicks{other.despawnTicks}, color{other.color}, movements{}, spawner{} {
    for (auto &mv : other.movements) {
        if (dynamic_cast<StraightLineMove*>(mv)) {
            movements.push_back(new StraightLineMove{*(dynamic_cast<StraightLineMove*>(mv))});
        } else if (dynamic_cast<SingleKeyMove*>(mv)) {
            movements.push_back(new SingleKeyMove{*(dynamic_cast<SingleKeyMove*>(mv))});
        } else if (dynamic_cast<ContinuousKeyMove*>(mv)) {
            movements.push_back(new ContinuousKeyMove{*(dynamic_cast<ContinuousKeyMove*>(mv))});
        } else if (dynamic_cast<SequenceMove*>(mv)) {
            movements.push_back(new SequenceMove{*(dynamic_cast<SequenceMove*>(mv))});
        }
    }
}

void Object::setRowPos(int row) {
    rowPos = row;
}

int Object::getRowPos() {
    return rowPos;
}

void Object::setColPos(int col) {
    colPos = col;
}

int Object::getColPos() {
    return colPos;
}

int Object::getHeight() {
    return height;
}

void Object::setHealth(int hlth) {
    hp = hlth;
}

int Object::getHealth() {
    return hp;
}

void Object::setAtk(int attack) {
    atk = attack;
}

int Object::getAtk() {
    return atk;
}

bool Object::getIsEnemy() {
    return isEnemy;
}

bool Object::getIsPlayer() {
    return isPlayer;
}

bool Object::getIsWall() {
    return isWall;
}

void Object::addMovement(Movement *m) {
    movements.push_back(m);
}

void Object::moveNewPosition(int curTick, char lastInput, char curInput) {
    if (hp <= 0) return;
    prevRowPos = rowPos;
    prevColPos = colPos;
    for (auto &mv : movements) {
        mv->applyMove(rowPos, colPos, curTick, reverseLeft, reverseRight, reflectRow, reflectCol, lastInput, curInput);
    }
}

void Object::movePrevPosition() {
    rowPos = prevRowPos;
    colPos = prevColPos;
}

void Object::reflectRowMovement() {
    reflectRow = !reflectRow;
    reverseRight = reverseLeft = false;
}

void Object::reflectColMovement() {
    reflectCol = !reflectCol;
    reverseRight = reverseLeft = false;
}

void Object::reverseMoveRight() {
    reverseRight = true;
    reverseLeft = false;
    reflectRow = !reflectRow;
    if (reflectCol) reflectCol = false;
}

void Object::reverseMoveLeft() {
    reverseLeft = true;
    reverseRight = false;
    reflectRow = !reflectRow;
    if (!reflectCol) reflectCol = true;
}

bool Object::checkDespawn() {
    if (hp <= 0) return true;
    if (rowPos < 0 || rowPos >= GAME_ROWS || colPos < 0 || colPos >= COLUMNS) ++despawnTicks;
    if (despawnTicks >= 10) {
        hp = 0;
        return true;
    }
    return false;
}

vector<pair<Object*, int>>& Object::getSpawn() {
    return spawner;
}

void Object::addSpawn(Object *obj, int tick) {
    spawner.push_back(make_pair(obj, tick));
}
