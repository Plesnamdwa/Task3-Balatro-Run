#pragma once

#include <random>
#include "Hand.h"

class HandGenerator {
private:
    std::mt19937 rng;

public:
    HandGenerator();
    Hand generateHand(int handSize = 8);
};
