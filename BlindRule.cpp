#include "BlindRule.h"
#include <iostream>

using namespace std;

BlindRule::BlindRule(int target) : targetScore(target) {}

bool BlindRule::checkBlind(int score) const {
    bool win = (score >= targetScore);
    cout << "[STEP 7: BLIND RULE]\n";
    cout << "   Final Score: " << score << " / Target Blind: " << targetScore
         << " -> Result: " << (win ? "WIN (Blind Defeated)" : "LOSE (Target Not Reached)") << "\n\n";
    return win;
}

int BlindRule::getTargetScore() const {
    return targetScore;
}
