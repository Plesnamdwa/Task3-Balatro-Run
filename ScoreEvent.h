#pragma once

#include <string>
#include "ChosenHand.h"
#include "PokerHand.h"

struct ScoreResult {
    PokerHand pokerHand = PokerHand::Unknown;
    std::string handName = "Unknown";
    int baseChips = 0;
    int cardChipsSum = 0;
    int baseMult = 1;
    int baseScore = 0;
};

struct ScoreEvent {
    ChosenHand hand;
    PokerHand pokerHand = PokerHand::Unknown;
    std::string handName = "Unknown";
    int baseChips = 0;
    int cardChipsSum = 0;
    int chips = 0;
    int mult = 1;
    int baseScore = 0;
    bool allCardsAreFace = false;
    bool firstFaceScored = false;
};
