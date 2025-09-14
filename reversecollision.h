#ifndef REVERSECOLLISION_H
#define REVERSECOLLISION_H
#include "collision.h"
#include "object.h"

class ReverseCollision: public Collision {
    int dir;

  public:
    ReverseCollision(Object *obj1, Object *obj2, int dir);
    bool detectCollision() override;
    void applyCollision(int tick, char lastInput, char curInput) override;
    ~ReverseCollision() override;
};

#endif
