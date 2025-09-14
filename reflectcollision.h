#ifndef REFLECTCOLLISION_H
#define REFLECTCOLLISION_H
#include "collision.h"

class ReflectCollision: public Collision {
  public:
    ReflectCollision(Object *obj1, Object *obj2);
    bool detectCollision() override;
    void applyCollision(int tick, char lastInput, char curInput) override;
    ~ReflectCollision() override;
};

#endif
