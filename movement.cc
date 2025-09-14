#include "movement.h"
using namespace std;

Movement::Movement(int tick): tick{tick} {}

Movement::Movement(const Movement &other): tick{other.tick} {}
