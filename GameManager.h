#pragma once

#include <vector>
#include "HandGenerator.h"
#include "HandPlayer.h"
#include "HandScoreTable.h"
#include "ScoringRule.h"
#include "JokerCard.h"
#include "BlindRule.h"
#include "RewardRule.h"
#include "HandChecker.h"

class GameManager {
private:
    HandGenerator handGenerator;
    HandPlayer handPlayer;
    HandScoreTable scoreTable;
    ScoringRule scoringRule;
    std::vector<JokerCard*> jokers;
    BlindRule blindRule;
    RewardRule rewardRule;

    void notifyAllObservers(ScoreEvent& eventData);

public:
    explicit GameManager(HandChecker* checkerChain, int blindTarget = 300);

    void addJoker(JokerCard* joker);
    HandScoreTable& getScoreTable();
    void runSession();
};
