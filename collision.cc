#include "object.h"
#include "collision.h"
using namespace std;

Collision::Collision(Object *obj1, Object *obj2): obj1{obj1}, obj2{obj2} {}

Object* Collision::getObj1() {
    return obj1;
}

Object* Collision::getObj2() {
    return obj2;
}
