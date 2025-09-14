#include "sequencemove.h"
#include "straightlinemove.h"
#include "singlekeymove.h"
#include "continuouskeymove.h"
#include "sequencemove.h"
using namespace std;

SequenceMove::SequenceMove(int tick): Movement{tick}, sequence{} {}

SequenceMove::SequenceMove(const SequenceMove &other): Movement{other}, sequence{} {
    for (auto &mv : other.sequence) {
        if (dynamic_cast<StraightLineMove*>(mv)) {
            sequence.push_back(new StraightLineMove{*(dynamic_cast<StraightLineMove*>(mv))});
        } else if (dynamic_cast<SingleKeyMove*>(mv)) {
            sequence.push_back(new SingleKeyMove{*(dynamic_cast<SingleKeyMove*>(mv))});
        } else if (dynamic_cast<ContinuousKeyMove*>(mv)) {
            sequence.push_back(new ContinuousKeyMove{*(dynamic_cast<ContinuousKeyMove*>(mv))});
        } else if (dynamic_cast<SequenceMove*>(mv)) {
            sequence.push_back(new SequenceMove{*(dynamic_cast<SequenceMove*>(mv))});
        }
    }
}

void SequenceMove::addMove(Movement *mv) {
    sequence.push_back(mv);
}

void SequenceMove::applyMove(int &rowPos, int &colPos, int curTick, bool reverseLeft, bool reverseRight, bool reflectRow, bool reflectCol, char lastInput, char curInput) {
    if (curTick % tick != 0) return;
    int sz = (int)sequence.size();
    sequence[(curTick / tick) % sz]->applyMove(rowPos, colPos, curTick, reverseLeft, reverseRight, reflectRow, reflectCol, lastInput, curInput);
}

SequenceMove::~SequenceMove() {
    for (auto &se : sequence) delete se;
}
