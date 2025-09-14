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
#include "collision.h"
#include "reflectcollision.h"
#include "stopcollision.h"
#include "reversecollision.h"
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
    Object *border = new Bitmap{0, 0, 1, 1000000000, 0, false, false, false, COLOR_WHITE};
    for (int r=0; r<GAME_ROWS; ++r) {
        for (int c=0; c<COLUMNS; ++c) {
            if ((r == 0 && c == 0) || (r == 0 && c == COLUMNS-1) || (r == GAME_ROWS-1 && c == 0) || (r == GAME_ROWS-1 && c == COLUMNS-1)) {
                border->addLinkedCharacter(r, c, '+', COLOR_YELLOW);
            } else if (r == 0) {
                border->addLinkedCharacter(r, c, '-', COLOR_YELLOW);
            } else if (c == 0 || c == COLUMNS-1) {
                border->addLinkedCharacter(r, c, '|', COLOR_YELLOW);
            }
        }
    }
    e.addObject(border);
    Object *borderBottom = new Rectangle{GAME_ROWS-1, 1, 1, COLUMNS-2, 2, 1000000000, 0, false, false, false, '-', COLOR_YELLOW};
    e.addObject(borderBottom);

    Object *paddleLeft = new Rectangle{18, 25, 1, 15, 1, 1000000000, 0, false, false, false, '=', COLOR_MAGENTA};
    Object *paddleRight = new Rectangle{18, 40, 1, 15, 1, 1000000000, 0, false, false, false, '=', COLOR_MAGENTA};
    e.addObject(paddleLeft);
    e.addObject(paddleRight);
    Movement *moveRightPaddleRight = new ContinuousKeyMove{0, 1, 1, 'd'};
    Movement *moveLeftPaddleRight = new ContinuousKeyMove{0, -1, 1, 'a'};
    Movement *moveRightPaddleLeft = new ContinuousKeyMove{0, 1, 1, 'd'};
    Movement *moveLeftPaddleLeft = new ContinuousKeyMove{0, -1, 1, 'a'};
    Collision *paddleRightCollision = new StopCollision{paddleRight, border}; 
    Collision *paddleLeftCollision = new StopCollision{paddleLeft, paddleRight};
    Collision *paddleLeftCollision2 = new StopCollision{paddleLeft, border};
    Collision *paddleRightCollision2 = new StopCollision{paddleRight, paddleLeft};
    e.addMovement(paddleRight, moveRightPaddleRight);
    e.addMovement(paddleRight, moveLeftPaddleRight);
    e.addMovement(paddleLeft, moveRightPaddleLeft);
    e.addMovement(paddleLeft, moveLeftPaddleLeft);
    e.addCollision(paddleRightCollision);
    e.addCollision(paddleLeftCollision);
    e.addCollision(paddleLeftCollision2);
    e.addCollision(paddleRightCollision2);

    Object *ball = new Character{12, 35, 1, 1, 1, false, true, false, 'O', COLOR_WHITE};
    e.addObject(ball);
    Movement *ballMove = new StraightLineMove{1, 1, 2};
    Collision *ballBorderCollision = new ReflectCollision{ball, border};
    Collision *ballPaddleRightCollision = new ReverseCollision{ball, paddleRight, 1};
    Collision *ballPaddleLeftCollision = new ReverseCollision{ball, paddleLeft, -1};
    e.addMovement(ball, ballMove);
    e.addCollision(ballBorderCollision);
    e.addCollision(ballPaddleRightCollision);
    e.addCollision(ballPaddleLeftCollision);

    for (int r = 5; r <= 7; ++r) {
        for (int c = 10; c <= 65; c+=5) {
            int clr = COLOR_RED;
            if (r == 6) clr = COLOR_GREEN;
            else if (r == 7) clr = COLOR_CYAN;
            Object *target = new Rectangle{r, c, 1, 5, 1, 1, 0, true, false, false, '#', clr};
            Collision *ballTargetCollision = new ReflectCollision{ball, target};
            e.addObject(target);
            e.addCollision(ballTargetCollision);
        }
    }

    e.setStatusLine1("score");
    e.setStatusLine2("bricks");
    e.setStatusLine3("breakout_scoreboard.txt");

    e.play();
    return 0;
}
