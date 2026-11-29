#pragma once

class RewardRule {
private:
    int baseReward;

public:
    explicit RewardRule(int base = 4);
    int earnMoney(bool win, int score) const;
};
