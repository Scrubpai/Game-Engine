#ifndef RENDERER_H
#define RENDERER_H
#include <string>

class Renderer {
  public:
    Renderer();
    void draw(int row, int col, char ch, int color);
    void drawString(int row, int col, const std::string &str);
    void drawStringPair(int row, int col, const std::string &str1, const std::string &str2);
    void drawPair(int row, int col, const std::string &str1, int value);
    char getInput();
    std::string getUsername();
    void clearScreen();
    void update();
    void updateScores();
    ~Renderer();
};

#endif
