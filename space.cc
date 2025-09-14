#include <iostream>
#include <string>
#include "engine.h"
#include "object.h"
#include "character.h"
#include "rectangle.h"
#include "bitmap.h"
#include "movement.h"
#include "straightlinemove.h"
#include "singlekeymove.h"
#include "continuouskeymove.h"
#include "sequencemove.h"
#include "collision.h"
#include "reflectcollision.h"
#include "stopcollision.h"
#include "reversecollision.h"
#include "battlecollision.h"
using namespace std;
const int GAME_ROWS = 22;
const int COLUMNS = 80;
const int COLOR_BLACK = 0;
const int COLOR_RED = 1;
const int COLOR_GREEN = 2;
const int COLOR_YELLOW = 3;
const int COLOR_BLUE = 4;
const int COLOR_MAGENTA = 5;
const int COLOR_CYAN = 6;
const int COLOR_WHITE = 7;

int main(int argc, char *argv[]) {
    Engine e;
    Object *border = new Bitmap{0, 0, 1, 1000000000, 100, false, false, false, COLOR_BLUE};
    for (int r=0; r<GAME_ROWS; ++r) {
        for (int c=0; c<COLUMNS; ++c) {
            if ((r == 0 && c == 0) || (r == 0 && c == COLUMNS-1) || (r == GAME_ROWS-1 && c == 0) || (r == GAME_ROWS-1 && c == COLUMNS-1)) {
                border->addLinkedCharacter(r, c, '+', COLOR_BLUE);
            } else if (r == 0 || r == GAME_ROWS-1) {
                border->addLinkedCharacter(r, c, '-', COLOR_BLUE);
            } else if (c == 0 || c == COLUMNS-1) {
                border->addLinkedCharacter(r, c, '|', COLOR_BLUE);
            }
        }
    }
    e.addObject(border);

    Object *playerBullet = new Character{-2, 2, 1, 1, 5, false, false, false, '|', COLOR_WHITE};
    Movement *playerBulletMove = new StraightLineMove{-1, 0, 3};
    playerBullet->addMovement(playerBulletMove);

    Object *me = new Bitmap{20, 37, 1, 10, 1, false, true, false, COLOR_WHITE};
    me->addLinkedCharacter(0, 0, '|', COLOR_BLUE);
    me->addLinkedCharacter(0, 1, '#', COLOR_MAGENTA);
    me->addLinkedCharacter(0, 2, '#', COLOR_MAGENTA);
    me->addLinkedCharacter(0, 3, '#', COLOR_MAGENTA);
    me->addLinkedCharacter(0, 4, '|', COLOR_CYAN);
    me->addLinkedCharacter(-1, 1, '/', COLOR_RED);
    me->addLinkedCharacter(-1, 3, '\\', COLOR_GREEN);
    me->addLinkedCharacter(-1, 2, 'o', COLOR_YELLOW);
    Movement *meMoveLeft = new SingleKeyMove{0, -1, 1, 'a'};
    Movement *meMoveRight = new SingleKeyMove{0, 1, 1, 'd'};
    e.addObject(me);
    e.addMovement(me, meMoveLeft);
    e.addMovement(me, meMoveRight);
    me->addSpawn(playerBullet, 10);
    Collision *borderCollision = new StopCollision{me, border};
    e.addCollision(borderCollision);

    vector<Object*> walls;
    for (int c=1; c<=COLUMNS-7; c+=9) {
        for (int i=13; i<=16; ++i) {
            for (int j=c; j<c+6; ++j) {
                Object *wall = new Character{i, j, 1, 1, 1, false, false, true, '#', COLOR_YELLOW};
                e.addObject(wall);
                walls.push_back(wall);
                Collision *wallcollision = new BattleCollision{playerBullet, wall};
                e.addSpawnerCollision(wallcollision);
            }
        }
    }

    for (int c=7; c<=67; c+=10) {
        Object *spaceship = new Bitmap{2, c, 1, 5, 1, true, false, false, COLOR_WHITE};
        spaceship->addLinkedCharacter(0, 0, '{', COLOR_GREEN);
        spaceship->addLinkedCharacter(0, 1, '@', COLOR_CYAN);
        spaceship->addLinkedCharacter(0, 2, '@', COLOR_CYAN);
        spaceship->addLinkedCharacter(0, 3, '}', COLOR_GREEN);
        spaceship->addLinkedCharacter(1, 0, '/', COLOR_CYAN);
        spaceship->addLinkedCharacter(1, 1, '\"', COLOR_GREEN);
        spaceship->addLinkedCharacter(1, 2, '\"', COLOR_GREEN);
        spaceship->addLinkedCharacter(1, 3, '\\', COLOR_CYAN);
        Movement *spaceshipMove = new SequenceMove{10};
        Movement *up = new StraightLineMove{-1, 0, 10};
        Movement *lft = new StraightLineMove{0, -1, 10};
        Movement *down = new StraightLineMove{1, 0, 10};
        Movement *rit = new StraightLineMove{0, 1, 10};
        spaceshipMove->addMove(up);
        spaceshipMove->addMove(lft);
        spaceshipMove->addMove(down);
        spaceshipMove->addMove(rit);
        e.addObject(spaceship);
        e.addMovement(spaceship, spaceshipMove);

        Object *bullet11 = new Character{2, 1, 1, 1, 1, false, false, false, '.', COLOR_GREEN};
        Movement *bullet11move = new StraightLineMove{1, 0, 3};
        bullet11->addMovement(bullet11move);

        Object *bullet12 = new Character{2, 2, 1, 1, 1, false, false, false, '.', COLOR_GREEN};
        Movement *bullet12move = new StraightLineMove{1, 0, 3};
        bullet12->addMovement(bullet12move);

        spaceship->addSpawn(bullet11, 80);
        spaceship->addSpawn(bullet12, 100);
        Collision *playerbulletcollision = new BattleCollision{playerBullet, spaceship};
        e.addSpawnerCollision(playerbulletcollision);

        Collision *bullet11collision = new BattleCollision{bullet11, me};
        e.addSpawnerCollision(bullet11collision);
        Collision *bullet12collision = new BattleCollision{bullet12, me};
        e.addSpawnerCollision(bullet12collision);

        for (auto &w : walls) {
            Collision *wallcollision1 = new BattleCollision{bullet11, w};
            Collision *wallcollision2 = new BattleCollision{bullet12, w};
            e.addSpawnerCollision(wallcollision1);
            e.addSpawnerCollision(wallcollision2);
        }
    }

    for (int c=11; c<=61; c+=10) {
        Object *spaceship = new Bitmap{5, c, 1, 5, 1, true, false, false, COLOR_WHITE};
        spaceship->addLinkedCharacter(0, 0, 'd', COLOR_RED);
        spaceship->addLinkedCharacter(0, 1, '0', COLOR_BLUE);
        spaceship->addLinkedCharacter(0, 2, '0', COLOR_BLUE);
        spaceship->addLinkedCharacter(0, 3, '0', COLOR_BLUE);
        spaceship->addLinkedCharacter(0, 4, 'm', COLOR_RED);
        spaceship->addLinkedCharacter(1, 0, '^', COLOR_BLUE);
        spaceship->addLinkedCharacter(1, 1, '/', COLOR_RED);
        spaceship->addLinkedCharacter(1, 3, '\\', COLOR_RED);
        spaceship->addLinkedCharacter(1, 4, '^', COLOR_BLUE);
        Movement *spaceshipMove = new SequenceMove{10};
        Movement *up = new StraightLineMove{-1, 0, 10};
        Movement *lft = new StraightLineMove{0, -1, 10};
        Movement *down = new StraightLineMove{1, 0, 10};
        Movement *rit = new StraightLineMove{0, 1, 10};
        spaceshipMove->addMove(up);
        spaceshipMove->addMove(lft);
        spaceshipMove->addMove(down);
        spaceshipMove->addMove(rit);
        e.addObject(spaceship);
        e.addMovement(spaceship, spaceshipMove);

        Object *bullet2 = new Character{1, 2, 1, 1, 3, false, false, false, '*', COLOR_MAGENTA};
        Movement *bullet2move = new StraightLineMove{1, 0, 3};
        bullet2->addMovement(bullet2move);

        spaceship->addSpawn(bullet2, 70);
        Collision *playerbulletcollision = new BattleCollision{playerBullet, spaceship};
        e.addSpawnerCollision(playerbulletcollision);

        Collision *bullet2collision = new BattleCollision{bullet2, me};
        e.addSpawnerCollision(bullet2collision);

        for (auto &w : walls) {
            Collision *wallcollision = new BattleCollision{bullet2, w};
            e.addSpawnerCollision(wallcollision);
        }
    }

    for (int c=7; c<=67; c+=10) {
        Object *spaceship = new Bitmap{8, c, 1, 5, 1, true, false, false, COLOR_WHITE};
        spaceship->addLinkedCharacter(0, 0, '/', COLOR_CYAN);
        spaceship->addLinkedCharacter(0, 1, 'M', COLOR_MAGENTA);
        spaceship->addLinkedCharacter(0, 2, 'M', COLOR_MAGENTA);
        spaceship->addLinkedCharacter(0, 3, '\\', COLOR_CYAN);
        spaceship->addLinkedCharacter(1, 0, '|', COLOR_CYAN);
        spaceship->addLinkedCharacter(1, 1, '=', COLOR_YELLOW);
        spaceship->addLinkedCharacter(1, 2, '=', COLOR_YELLOW);
        spaceship->addLinkedCharacter(1, 3, '|', COLOR_CYAN);
        Movement *spaceshipMove = new SequenceMove{10};
        Movement *up = new StraightLineMove{-1, 0, 10};
        Movement *lft = new StraightLineMove{0, -1, 10};
        Movement *down = new StraightLineMove{1, 0, 10};
        Movement *rit = new StraightLineMove{0, 1, 10};
        spaceshipMove->addMove(up);
        spaceshipMove->addMove(lft);
        spaceshipMove->addMove(down);
        spaceshipMove->addMove(rit);
        e.addObject(spaceship);
        e.addMovement(spaceship, spaceshipMove);

        Object *bullet31 = new Character{2, 1, 1, 1, 2, false, false, false, '~', COLOR_RED};
        Movement *bullet31move = new StraightLineMove{1, 0, 3};
        bullet31->addMovement(bullet31move);

        Object *bullet32 = new Character{2, 2, 1, 1, 2, false, false, false, '~', COLOR_RED};
        Movement *bullet32move = new StraightLineMove{1, 0, 3};
        bullet32->addMovement(bullet32move);

        spaceship->addSpawn(bullet31, 60);
        spaceship->addSpawn(bullet32, 90);
        Collision *playerbulletcollision = new BattleCollision{playerBullet, spaceship};
        e.addSpawnerCollision(playerbulletcollision);

        Collision *bullet31collision = new BattleCollision{bullet31, me};
        e.addSpawnerCollision(bullet31collision);
        Collision *bullet32collision = new BattleCollision{bullet32, me};
        e.addSpawnerCollision(bullet32collision);

        for (auto &w : walls) {
            Collision *wallcollision1 = new BattleCollision{bullet31, w};
            Collision *wallcollision2 = new BattleCollision{bullet32, w};
            e.addSpawnerCollision(wallcollision1);
            e.addSpawnerCollision(wallcollision2);
        }
    }

    e.setStatusLine1("score");
    e.setStatusLine2("health");
    e.setStatusLine3("space_scoreboard.txt");
    e.play();
}
