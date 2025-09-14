#include "display.h"
using namespace std;

const int ROWS = 25;
const int GAME_ROWS = 22;
const int COLUMNS = 80;

Display::Display(): render{} {}

void Display::draw(State &grid, const string &str1, const string &str2, const string &str3) {
    for (int r=0; r<GAME_ROWS; ++r) {
        for (int c=0; c<COLUMNS; ++c) {
            pair<char, int> cell = grid.get(r, c);
            char ch = cell.first;
            int color = cell.second;
            render.draw(r, c, ch, color);
        }
    }
    render.drawString(22, 0, str1);
    render.drawString(23, 0, str2);
    render.drawString(24, 0, str3);
    render.update();
}

string Display::drawStartScreen() {
    // Print the title
    render.drawString((ROWS / 2) - 2, (COLUMNS - 12) / 2, "Welcome to Age");
    // Print the subtitle
    render.drawString((ROWS / 2), (COLUMNS - 10) / 2, "By: Louis Sun");
    // Add vertical space
    render.drawString((ROWS / 2) + 2, (COLUMNS - 1) / 2, "-");
    // Print instructions
    render.drawString((ROWS / 2) + 4, (COLUMNS - 54) / 2, "Instructions: Press A to move left, and press D to move right");
    // Print input instructions
    render.drawString((ROWS / 2) + 6, (COLUMNS - 19) / 2, "Enter your username: ");
    return render.getUsername();
}

void Display::drawScores(Scoreboard &rankings) {
    vector<pair<string, int>> scr = rankings.getScore();
    render.clearScreen();
    // Print the title
    render.drawString(1, (COLUMNS - 9) / 2, "Scoreboard");
    render.drawStringPair(3, (COLUMNS - 20) / 2, "Username", "Score");
    render.drawString(4, (COLUMNS - 20) / 2, "---------------------");
    // Print user scores
    int row = 5;
    for (const auto &pair : scr) {
        if (row > ROWS) break;
        render.drawPair(row, (COLUMNS - 20) / 2, pair.first, pair.second);
        ++row;
    }
    render.updateScores();
}

char Display::getInput() {
    return render.getInput();
}

void Display::clear(State &grid) {
    render.clearScreen();
    grid.clear();
}

Display::~Display() {}
