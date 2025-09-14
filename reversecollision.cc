#include "reversecollision.h"
using namespace std;

const int GAME_ROWS = 22;
const int COLUMNS = 80;

ReverseCollision::ReverseCollision(Object *obj1, Object *obj2, int dir): Collision{obj1, obj2}, dir{dir} {}

bool ReverseCollision::detectCollision() {
    if (obj1->getHealth() <= 0 || obj2->getHealth() <= 0) return false;
    if (obj1->getHeight() != obj2->getHeight()) return false;
    for (int r=0; r<GAME_ROWS; ++r) {
        for (int c=0; c<COLUMNS; ++c) {
            if (obj1->isOccupied(r, c) && obj2->isOccupied(r, c)) return true;
        }
    }
    return false;
}

void ReverseCollision::applyCollision(int tick, char lastInput, char curInput) {
    obj1->movePrevPosition();
    if (dir == 1) {
        obj1->reverseMoveRight();
    } else {
        obj1->reverseMoveLeft();
    }
}

ReverseCollision::~ReverseCollision() {}
