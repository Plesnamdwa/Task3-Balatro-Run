#include "ScoringRule.h"
#include <iostream>

using namespace std;

ScoringRule::ScoringRule(HandChecker* chain, const HandScoreTable* table)
    : handChain(chain), scoreTable(table) {}

ScoreResult ScoringRule::getBaseScore(const ChosenHand& chosenHand) const {
    cout << "[STEP 3: GET BASE SCORE (CHAIN CHECKER + HAND SCORE TABLE)]\n";

    ScoreResult result;

    if (!chosenHand.isValid()) {
        cout << "   [Warning] ChosenHand kosong atau tidak valid. Base score = 0.\n\n";
        return result;
    }

    if (handChain == nullptr || scoreTable == nullptr) {
        cout << "   [Error] HandChecker atau HandScoreTable belum terpasang. Base score = 0.\n\n";
        return result;
    }

    PokerHand detectedHand = handChain->check(chosenHand);

    int cardChipsSum = 0;
    for (const auto& card : chosenHand.getCards()) {
        cardChipsSum += card.getChipValue();
    }

    result.pokerHand = detectedHand;
    result.handName = pokerHandToString(detectedHand);
    result.baseChips = scoreTable->getChips(detectedHand);
    result.cardChipsSum = cardChipsSum;
    result.baseMult = scoreTable->getMultiplier(detectedHand);
    result.baseScore = (result.baseChips + result.cardChipsSum) * result.baseMult;

    cout << "\n   Detected Hand : " << result.handName << "\n";
    cout << "   Score Table   : " << result.baseChips << " Base Chips x " << result.baseMult << " Base Mult\n";
    cout << "   Base Score    : (" << result.baseChips << " Base Chips + "
         << result.cardChipsSum << " Card Chips) x " << result.baseMult
         << " Base Mult = " << result.baseScore << "\n\n";

    return result;
}
