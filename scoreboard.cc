#include "scoreboard.h"
using namespace std;

Scoreboard::Scoreboard(): scoreFile{} {}

int Scoreboard::convertInt(const string &str) {
    int sz = (int)str.size();
    int res = 0;
    for (int i=0; i<sz; ++i)  {
        res = res * 10 + (str[i] - '0');
    }
    return res;
}

void Scoreboard::addScore(string user, int val) {
    ofstream f{scoreFile, ios::app};
    f << user << endl;
    f << val << endl;
}

vector<pair<string, int>> Scoreboard::getScore() {
    ifstream f{scoreFile};
    f >> noskipws;
    string user;
    string val;
    vector<pair<string, int>> scores;
    while (getline(f, user)) {
        getline(f, val);
        scores.push_back(make_pair(user, convertInt(val)));
    }
    static const auto comparePairs = [](const pair<string, int>& a, const pair<string, int>& b) {
        return a.second > b.second;
    };
    std::sort(scores.begin(), scores.end(), comparePairs);
    return scores;
}

void Scoreboard::setScore(const string &fileName) {
    scoreFile = fileName;
}

Scoreboard::~Scoreboard() {}
