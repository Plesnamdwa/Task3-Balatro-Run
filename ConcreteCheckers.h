#pragma once

#include "HandChecker.h"

class FlushFiveChecker : public HandChecker {
public:
    FlushFiveChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class FlushHouseChecker : public HandChecker {
public:
    FlushHouseChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class FiveOfAKindChecker : public HandChecker {
public:
    FiveOfAKindChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class StraightFlushChecker : public HandChecker {
public:
    StraightFlushChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class FourOfAKindChecker : public HandChecker {
public:
    FourOfAKindChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class FullHouseChecker : public HandChecker {
public:
    FullHouseChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class FlushChecker : public HandChecker {
public:
    FlushChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class StraightChecker : public HandChecker {
public:
    StraightChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class ThreeOfAKindChecker : public HandChecker {
public:
    ThreeOfAKindChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class TwoPairChecker : public HandChecker {
public:
    TwoPairChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class PairChecker : public HandChecker {
public:
    PairChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};

class HighCardChecker : public HandChecker {
public:
    HighCardChecker();
    bool matches(const std::vector<Card>& cards) const override;
    PokerHand getPokerHand() const override;
};
