#ifndef DISPLAY_H
#define DISPLAY_H
#include <string>
#include <utility>
#include <vector>
#include "state.h"
#include "renderer.h"
#include "scoreboard.h"

class Display {
    Renderer render;

  public:
    Display();
    void draw(State &grid, const std::string &str1, const std::string &str2, const std::string &str3);
    std::string drawStartScreen();
    void drawScores(Scoreboard &rankings);
    char getInput();
    void clear(State &grid);
    ~Display();
};

#endif
