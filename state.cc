#include "state.h"
#include <utility>
using namespace std;

const int GAME_ROWS = 22;
const int COLUMNS = 80;

State::State() {
    for (int r=0; r<GAME_ROWS; ++r) {
        for (int c=0; c<COLUMNS; ++c) {
            grid[make_pair(r, c)] = make_pair(0, make_pair(' ', 7));
        }
    }
}

void State::update(int row, int col, int height, char ch, int color) {
    pair<int, pair<char, int>> cur = grid[make_pair(row, col)];
    int curHeight = cur.first;

    if (height > curHeight) {
        grid[make_pair(row, col)] = make_pair(height, make_pair(ch, color));
    }
}

pair<char, int> State::get(int row, int col) {
    pair<char, int> res = grid[make_pair(row, col)].second;
    return res;
}

void State::clear() {
    for (int r=0; r<GAME_ROWS; ++r) {
        for (int c=0; c<COLUMNS; ++c) {
            grid[make_pair(r, c)] = make_pair(0, make_pair(' ', 7));
        }
    }
}

State::~State() {}
