#include "reflectcollision.h"
using namespace std;

const int GAME_ROWS = 22;
const int COLUMNS = 80;

ReflectCollision::ReflectCollision(Object *obj1, Object *obj2): Collision{obj1, obj2} {}

bool ReflectCollision::detectCollision() {
    if (obj1->getHealth() <= 0 || obj2->getHealth() <= 0) return false;
    if (obj1->getHeight() != obj2->getHeight()) return false;
    int curRowPos = obj1->getRowPos();
    int curColPos = obj1->getColPos();
    obj1->movePrevPosition();
    int prevRowPos = obj1->getRowPos();
    int prevColPos = obj1->getColPos();
    obj1->setRowPos(curRowPos);
    obj1->setColPos(curColPos);

    if (obj2->isOccupied(prevRowPos+1, prevColPos) || 
            obj2->isOccupied(prevRowPos-1, prevColPos) ||
            obj2->isOccupied(prevRowPos, prevColPos+1) ||
            obj2->isOccupied(prevRowPos, prevColPos-1)) return true;
    return false;
}

void ReflectCollision::applyCollision(int tick, char lastInput, char curInput) {
    obj1->movePrevPosition();
    int prevRowPos = obj1->getRowPos();
    int prevColPos = obj1->getColPos();
    int hlth = obj2->getHealth();
    obj2->setHealth(hlth-1);
    if ((obj2->isOccupied(prevRowPos+1, prevColPos) && obj2->isOccupied(prevRowPos, prevColPos+1)) || // bottom right corner
            (obj2->isOccupied(prevRowPos-1, prevColPos) && obj2->isOccupied(prevRowPos, prevColPos+1)) || // top right corner
            (obj2->isOccupied(prevRowPos-1, prevColPos) && obj2->isOccupied(prevRowPos, prevColPos-1)) ||  // top left corner
            (obj2->isOccupied(prevRowPos+1, prevColPos) && obj2->isOccupied(prevRowPos, prevColPos-1))) { // bottom left corner
        obj1->reflectRowMovement();
        obj1->reflectColMovement();
        obj1->moveNewPosition(0, lastInput, curInput);
    } else if (obj2->isOccupied(prevRowPos+1, prevColPos)) { // coming from above
        obj1->reflectRowMovement();
        obj1->moveNewPosition(0, lastInput, curInput);
    } else if (obj2->isOccupied(prevRowPos-1, prevColPos)) { // coming from below
        obj1->reflectRowMovement();
        obj1->moveNewPosition(0, lastInput, curInput);
    } else if (obj2->isOccupied(prevRowPos, prevColPos+1)) { // coming from the left
        obj1->reflectColMovement();
        obj1->moveNewPosition(0, lastInput, curInput);
    } else { // coming from the right
        obj1->reflectColMovement();
        obj1->moveNewPosition(0, lastInput, curInput);
    }
}

ReflectCollision::~ReflectCollision() {}
