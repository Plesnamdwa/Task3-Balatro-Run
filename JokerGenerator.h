#pragma once

#include <vector>
#include <memory>
#include <random>
#include "JokerCard.h"

class JokerGenerator {
private:
    std::mt19937 rng;

    static constexpr int TOTAL_VARIANTS = 7;
    std::unique_ptr<JokerCard> createJokerByIndex(int idx) const;

public:
    JokerGenerator();
    std::vector<std::unique_ptr<JokerCard>> generateJokers(int minCount = 3, int maxCount = 5);
};
