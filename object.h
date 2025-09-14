#ifndef OBJECT_H
#define OBJECT_H
#include <vector>
#include <utility>
#include <memory>
#include "state.h"
#include "movement.h"

class Object {
  protected:
    int rowPos;
    int colPos;
    int prevRowPos;
    int prevColPos;
    int height;
    int hp;
    int atk;
    bool isEnemy;
    bool isPlayer;
    bool isWall;
    bool reflectRow;
    bool reflectCol;
    bool reverseRight;
    bool reverseLeft;
    int despawnTicks;
    int color;
    std::vector<Movement*> movements;
    std::vector<std::pair<Object*, int>> spawner;

  public:
    Object(int rowPos, int colPos, int height, int hp, int atk, bool isEnemy, bool isPlayer, bool isWall, int color);
    Object(const Object &other);
    void setRowPos(int row);
    int getRowPos();
    void setColPos(int col);
    int getColPos();
    int getHeight();
    void setHealth(int hlth);
    int getHealth();
    void setAtk(int attack);
    int getAtk();
    bool getIsEnemy();
    bool getIsPlayer();
    bool getIsWall();
    void addMovement(Movement *m);
    void moveNewPosition(int curTick, char lastInput, char curInput);
    void movePrevPosition();
    void reflectRowMovement();
    void reflectColMovement();
    void reverseMoveRight();
    void reverseMoveLeft();
    bool checkDespawn();
    std::vector<std::pair<Object*, int>>& getSpawn();
    void addSpawn(Object *obj, int tick);
    virtual void addLinkedCharacter(int rowOffset, int colOffset, char ch, int color) = 0;
    virtual bool isOccupied(int row, int col) = 0;
    virtual void draw(State &grid) = 0;
    virtual ~Object() {}
};

#endif
