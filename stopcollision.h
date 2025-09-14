#ifndef STOPCOLLISION_H
#define STOPCOLLISION_H
#include "collision.h"
#include "object.h"

class StopCollision: public Collision {
  public:
    StopCollision(Object *obj1, Object *obj2);
    bool detectCollision() override;
    void applyCollision(int tick, char lastInput, char curInput) override;
    ~StopCollision();
};

#endif
