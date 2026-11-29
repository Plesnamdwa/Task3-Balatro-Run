#pragma once

#include "HandChecker.h"
#include "HandScoreTable.h"
#include "ChosenHand.h"
#include "ScoreEvent.h"

class ScoringRule {
private:
    HandChecker* handChain;
    const HandScoreTable* scoreTable;

public:
    ScoringRule(HandChecker* chain, const HandScoreTable* table);
    ScoreResult getBaseScore(const ChosenHand& chosenHand) const;
};
