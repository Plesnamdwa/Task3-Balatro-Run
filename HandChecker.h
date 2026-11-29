#pragma once

#include <string>
#include <vector>
#include <map>
#include "Card.h"
#include "ChosenHand.h"
#include "PokerHand.h"

class HandChecker {
protected:
    HandChecker* nextChecker = nullptr;
    std::string checkerName;

public:
    explicit HandChecker(std::string name);
    virtual ~HandChecker() = default;

    void setNext(HandChecker* next);
    std::string getName() const;

    PokerHand check(const ChosenHand& chosenHand, int step = 1) const;

    virtual bool matches(const std::vector<Card>& cards) const = 0;
    virtual PokerHand getPokerHand() const = 0;

protected:
    std::map<int, int> getRankFrequencies(const std::vector<Card>& cards) const;
    std::map<char, int> getSuitFrequencies(const std::vector<Card>& cards) const;
    bool isFlush(const std::vector<Card>& cards) const;
    bool isStraight(const std::vector<Card>& cards) const;
    bool hasRankCount(const std::vector<Card>& cards, int requiredCount) const;
    bool isFullHouseRanks(const std::vector<Card>& cards) const;
};
