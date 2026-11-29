#include "RewardRule.h"
#include <iostream>

using namespace std;

RewardRule::RewardRule(int base) : baseReward(base) {}

int RewardRule::earnMoney(bool win, int score) const {
    cout << "[STEP 8: REWARD RULE]\n";
    if (!win) {
        cout << "   Blind failed -> Reward: $0\n\n";
        return 0;
    }

    int scoreBonus = score / 100;
    int totalReward = baseReward + scoreBonus;
    cout << "   Blind cleared! Base Reward ($" << baseReward << ") + Score Bonus ($"
         << scoreBonus << ") = $" << totalReward << "\n\n";
    return totalReward;
}
