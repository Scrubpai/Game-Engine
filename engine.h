#ifndef ENGINE_H
#define ENGINE_H
#include <string>
#include <memory>
#include <vector>
#include <map>
#include <utility>
#include "display.h"
#include "state.h"
#include "object.h"
#include "movement.h"
#include "collision.h"
#include "scoreboard.h"

class Engine {
    Display display;
    State gameBoard;
    bool win;
    bool lose;
    int cntEnemies;
    int totalScore;
    std::string status1Value;
    std::string status2Value;
    std::string status1;
    std::string status2;
    std::string status3;
    std::vector<Object*> objects;
    std::vector<Collision*> collisions;
    std::vector<Collision*> spawnerCollisions;
    Scoreboard rankings;

  public:
    Engine();
    void addObject(Object *obj);
    void addMovement(Object *obj, Movement *mv);
    void addCollision(Collision *c);
    void addSpawnerCollision(Collision *c);
    void setStatusLine1(std::string str);
    void setStatusLine2(std::string str);
    void setStatusLine3(std::string str);
    void play();
    ~Engine();
};

#endif
