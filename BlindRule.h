#pragma once

class BlindRule {
private:
    int targetScore;

public:
    explicit BlindRule(int target = 150);

    bool checkBlind(int score) const;
    int getTargetScore() const;
};
