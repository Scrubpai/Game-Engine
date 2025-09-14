#include <chrono>
#include <iostream>
#include <ncurses.h>
#include "engine.h"
#include "character.h"
#include "rectangle.h"
#include "bitmap.h"
#include "straightlinemove.h"
#include "continuouskeymove.h"
#include "singlekeymove.h"
#include "battlecollision.h"
using namespace std;
using std::chrono::high_resolution_clock;
using std::chrono::milliseconds;
using std::chrono::duration;

const int CLOCK = 50;

Engine::Engine(): display{}, gameBoard{}, win{false}, lose{false}, cntEnemies{0}, totalScore{0}, status1Value{}, status2Value{}, status1{"Status line 1"}, status2{"Status line 2"}, status3{"Status line 3"}, objects{}, collisions{}, spawnerCollisions{}, rankings{} {}

void Engine::addObject(Object *obj) {
    objects.push_back(obj);
    if (obj->getIsEnemy()) ++cntEnemies;
}

void Engine::addMovement(Object *obj, Movement *mv) {
    obj->addMovement(mv);
}

void Engine::addCollision(Collision *c) {
    collisions.push_back(c);
}

void Engine::addSpawnerCollision(Collision *c) {
    spawnerCollisions.push_back(c);
}

void Engine::setStatusLine1(string str) {
    status1Value = str;
}

void Engine::setStatusLine2(string str) {
    status2Value = str;
}

void Engine::setStatusLine3(string str) {
    status3 = str;
}

void Engine::play() {
    auto lastUpdate = high_resolution_clock::now();
    milliseconds tickRate(CLOCK);
    int tick = 0;
    char input = ERR;
    string username = display.drawStartScreen();
    rankings.setScore(status3);
    status3 = "User: " + username;

    for (auto &obj : objects) {
        obj->draw(gameBoard);
    }
    int endTick = 0;
    while (true) {
        auto now = high_resolution_clock::now();
        duration<double, std::milli> elapsed = now - lastUpdate;

        if (elapsed >= tickRate) {
            char ch = display.getInput();
            if (ch == 'q') return;
            display.clear(gameBoard);
            if (ch != ERR) input = ch;

            vector<Collision*> newCollisions;
            for (auto &c : collisions) {
                if (c->getObj1()->checkDespawn() || c->getObj2()->checkDespawn()) {
                    delete c;
                    continue;
                }
                newCollisions.push_back(c);
            }
            collisions = newCollisions;
            vector<Collision*> newSpawnerCollisions;
            for (auto &c : spawnerCollisions) {
                if (c->getObj2()->checkDespawn()) {
                    delete c;
                    continue;
                }
                newSpawnerCollisions.push_back(c);
            }
            spawnerCollisions = newSpawnerCollisions;
            vector<Object*> newObjects;
            for (auto &o : objects) {
                if (o->checkDespawn()) {
                    delete o;
                } else {
                    newObjects.push_back(o);
                }
            }
            objects = newObjects;

            for (auto &obj : objects) {
                obj->moveNewPosition(tick, input, ch);
            }
            for (auto &c : collisions) {
                if (c->detectCollision()) {
                    c->applyCollision(tick, input, ch);
                }
            }

            /*vector<Object*> tmpObjects{};
            for (auto &obj : objects) {
                int sv = obj->getSpawn();
                if (sv == 0) continue;
                vector<pair<pair<int, int>, pair<int, int>>> tmp = obj->spawnObject();
                for (int i=0; i<(int)tmp.size(); ++i) {
                    int tk = tmp[i].first.first;
                    int atk = tmp[i].first.second;
                    int ro = tmp[i].second.first;
                    int co = tmp[i].second.second;
                    int clr = COLOR_WHITE;
                    char bullet = '|';
                    if (atk == 1) { bullet = '.'; clr = COLOR_GREEN; }
                    else if (atk == 2) { bullet = '~'; clr = COLOR_RED; }
                    else if (atk == 3) { bullet = '*'; clr = COLOR_MAGENTA; }
                    if (tick % tk == 0) {
                        int rpos = obj->getRowPos() + ro;
                        int cpos = obj->getColPos() + co;
                        Object *spawn = new Character{rpos, cpos, 1, 1, atk, false, false, false, bullet, clr};
                        Movement *m = new StraightLineMove{sv, 0, 3};
                        spawn->addMovement(m);
                        tmpObjects.push_back(spawn);
                        for (auto &o : objects) {
                            if ((sv == 1 && (o->getIsPlayer() || o->getIsWall())) || (sv == -1 && (o->getIsEnemy() || o->getIsWall()))) {
                                Collision *bc = new BattleCollision{spawn, o};
                                collisions.push_back(bc);
                            }
                        }
                    }
                }
            }
            for (auto &obj : tmpObjects) objects.push_back(obj);
            tmpObjects.clear();*/

            vector<Object*> tmpObjects{};
            for (auto &obj : objects) {
                if (obj->getHealth() <= 0) continue;
                vector<pair<Object*, int>> spawn = obj->getSpawn();
                for (auto &sp : spawn) {
                    if (tick % sp.second != 0) continue;
                    Object *newObj;
                    if (dynamic_cast<Character*>(sp.first)) {
                        newObj = new Character{*(dynamic_cast<Character*>(sp.first))};
                    } else if (dynamic_cast<Rectangle*>(sp.first)) {
                        newObj = new Rectangle{*(dynamic_cast<Rectangle*>(sp.first))};
                    } else if (dynamic_cast<Bitmap*>(sp.first)) {
                        newObj = new Bitmap{*(dynamic_cast<Bitmap*>(sp.first))};
                    }
                    newObj->setRowPos(newObj->getRowPos() + obj->getRowPos());
                    newObj->setColPos(newObj->getColPos() + obj->getColPos());
                    tmpObjects.push_back(newObj);
                    for (auto &co : spawnerCollisions) {
                        if (co->getObj1() == sp.first) {
                            if (dynamic_cast<BattleCollision*>(co)) {
                                Collision *bc = new BattleCollision{newObj, co->getObj2()};
                                collisions.push_back(bc);
                            }
                        }
                    }
                }
            }
            for (auto &obj : tmpObjects) objects.push_back(obj);
            tmpObjects.clear();

            for (auto &obj : objects) {
                obj->draw(gameBoard);
            }
            int totalHealth = 0;
            for (auto &obj : objects) {
                int hlth = obj->getHealth();
                if (obj->getIsEnemy()) {
                    if (hlth <= 0) {
                        --cntEnemies;
                        totalScore += 100;
                    }
                } else if (obj->getIsPlayer()) {
                    totalHealth += hlth;
                }
            }
            if (cntEnemies <= 0) win = true;
            else if (totalHealth <= 0) lose = true;

            if (!win && !lose) {
                status1 = "Score: " + to_string(totalScore);
            } else if (win) {
                status1 = "You win. Your final score is: " + to_string(totalScore);
                ++endTick;
            } else if (lose) {
                status1 = "You lose. Your final score is: " + to_string(totalScore);
                ++endTick;
            }
            if (endTick > 50) break;
            if (status2Value == "health") {
                status2 = "Health: " + to_string(totalHealth);
            } else if (status2Value == "bricks") {
                status2 = "Bricks Left: " + to_string(cntEnemies);
            }

            display.draw(gameBoard, status1, status2, status3);
            lastUpdate = now;
            tick += 1;
            if (tick == std::numeric_limits<int>::max()-1) tick = 0;
        }
    }
    rankings.addScore(username, totalScore);
    display.drawScores(rankings);
}

Engine::~Engine() {
    for (auto &obj : objects) delete obj;
    for (auto &col : collisions) delete col;
    for (auto &col : spawnerCollisions) delete col;
}
