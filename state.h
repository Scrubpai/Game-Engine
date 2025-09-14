#ifndef STATE_H
#define STATE_H
#include <map>
#include <utility>

class State {
    std::map<std::pair<int, int>, std::pair<int, std::pair<char, int>>> grid;

  public:
    State();
    void update(int row, int col, int height, char ch, int color);
    std::pair<char, int> get(int row, int col);
    void clear();
    ~State();
};

#endif
