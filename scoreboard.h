#ifndef SCOREBOARD_H
#define SCOREBOARD_H
#include <fstream>
#include <algorithm>
#include <vector>
#include <utility>
#include <string>

class Scoreboard {
    std::string scoreFile;

  private:
    int convertInt(const std::string &str);

  public:
    Scoreboard();
    void addScore(std::string user, int val);
    std::vector<std::pair<std::string, int>> getScore();
    void setScore(const std::string &fileName);
    ~Scoreboard();
};

#endif
