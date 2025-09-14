#ifndef COLLISION_H
#define COLLISION_H
#include "object.h"

class Collision {
  protected:
    Object *obj1;
    Object *obj2;

  public:
    Collision(Object *obj1, Object *obj2);
    Object *getObj1();
    Object *getObj2();
    virtual bool detectCollision() = 0;
    virtual void applyCollision(int tick, char lastInput, char curInput) = 0;
    virtual ~Collision() {}
};

#endif
