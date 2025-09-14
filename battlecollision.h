#ifndef BATTLECOLLISION_H
#define BATTLECOLLISION_H
#include "collision.h"
#include "object.h"

class BattleCollision: public Collision {
  public:
    BattleCollision(Object *obj1, Object *obj2);
    bool detectCollision() override;
    void applyCollision(int tick, char lastInput, char curInput) override;
    ~BattleCollision();
};

#endif
