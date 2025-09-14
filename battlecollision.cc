#include "battlecollision.h"
using namespace std;

const int GAME_ROWS = 22;
const int COLUMNS = 80;

BattleCollision::BattleCollision(Object *obj1, Object *obj2): Collision{obj1, obj2} {}

bool BattleCollision::detectCollision() {
    if (obj1->getHealth() <= 0 || obj2->getHealth() <= 0) return false;
    if (obj1->getHeight() != obj2->getHeight()) return false;
    for (int r=0; r<GAME_ROWS; ++r) {
        for (int c=0; c<COLUMNS; ++c) {
            if (obj1->isOccupied(r, c) && obj2->isOccupied(r, c)) return true;
        }
    }
    return false;
}

void BattleCollision::applyCollision(int tick, char lastInput, char curInput) {
    int obj1Health = obj1->getHealth();
    int obj1Atk = obj1->getAtk();
    int obj2Health = obj2->getHealth();
    obj1->setHealth(obj1Health-1);
    obj2->setHealth(obj2Health-obj1Atk);
}

BattleCollision::~BattleCollision() {}
