#include "ConcreteCheckers.h"

using namespace std;

// 1. Flush Five
FlushFiveChecker::FlushFiveChecker() : HandChecker("Flush Five (Secret Hand)") {}
bool FlushFiveChecker::matches(const vector<Card>& cards) const {
    return cards.size() >= 5 && hasRankCount(cards, 5) && isFlush(cards);
}
PokerHand FlushFiveChecker::getPokerHand() const {
    return PokerHand::FlushFive;
}

// 2. Flush House
FlushHouseChecker::FlushHouseChecker() : HandChecker("Flush House (Secret Hand)") {}
bool FlushHouseChecker::matches(const vector<Card>& cards) const {
    return cards.size() >= 5 && isFlush(cards) && isFullHouseRanks(cards);
}
PokerHand FlushHouseChecker::getPokerHand() const {
    return PokerHand::FlushHouse;
}

// 3. Five of a Kind
FiveOfAKindChecker::FiveOfAKindChecker() : HandChecker("Five of a Kind (Secret Hand)") {}
bool FiveOfAKindChecker::matches(const vector<Card>& cards) const {
    return cards.size() >= 5 && hasRankCount(cards, 5);
}
PokerHand FiveOfAKindChecker::getPokerHand() const {
    return PokerHand::FiveOfAKind;
}

// 4. Straight Flush
StraightFlushChecker::StraightFlushChecker() : HandChecker("Straight Flush") {}
bool StraightFlushChecker::matches(const vector<Card>& cards) const {
    return isStraight(cards) && isFlush(cards);
}
PokerHand StraightFlushChecker::getPokerHand() const {
    return PokerHand::StraightFlush;
}

// 5. Four of a Kind
FourOfAKindChecker::FourOfAKindChecker() : HandChecker("Four of a Kind") {}
bool FourOfAKindChecker::matches(const vector<Card>& cards) const {
    return hasRankCount(cards, 4);
}
PokerHand FourOfAKindChecker::getPokerHand() const {
    return PokerHand::FourOfAKind;
}

// 6. Full House
FullHouseChecker::FullHouseChecker() : HandChecker("Full House") {}
bool FullHouseChecker::matches(const vector<Card>& cards) const {
    return isFullHouseRanks(cards);
}
PokerHand FullHouseChecker::getPokerHand() const {
    return PokerHand::FullHouse;
}

// 7. Flush
FlushChecker::FlushChecker() : HandChecker("Flush") {}
bool FlushChecker::matches(const vector<Card>& cards) const {
    return isFlush(cards);
}
PokerHand FlushChecker::getPokerHand() const {
    return PokerHand::Flush;
}

// 8. Straight
StraightChecker::StraightChecker() : HandChecker("Straight") {}
bool StraightChecker::matches(const vector<Card>& cards) const {
    return isStraight(cards);
}
PokerHand StraightChecker::getPokerHand() const {
    return PokerHand::Straight;
}

// 9. Three of a Kind
ThreeOfAKindChecker::ThreeOfAKindChecker() : HandChecker("Three of a Kind") {}
bool ThreeOfAKindChecker::matches(const vector<Card>& cards) const {
    return hasRankCount(cards, 3);
}
PokerHand ThreeOfAKindChecker::getPokerHand() const {
    return PokerHand::ThreeOfAKind;
}

// 10. Two Pair
TwoPairChecker::TwoPairChecker() : HandChecker("Two Pair") {}
bool TwoPairChecker::matches(const vector<Card>& cards) const {
    auto rankFreqs = getRankFrequencies(cards);
    int pairCount = 0;
    for (const auto& entry : rankFreqs) {
        if (entry.second >= 2) {
            pairCount++;
        }
    }
    return pairCount >= 2;
}
PokerHand TwoPairChecker::getPokerHand() const {
    return PokerHand::TwoPair;
}

// 11. Pair
PairChecker::PairChecker() : HandChecker("Pair") {}
bool PairChecker::matches(const vector<Card>& cards) const {
    return hasRankCount(cards, 2);
}
PokerHand PairChecker::getPokerHand() const {
    return PokerHand::Pair;
}

// 12. High Card
HighCardChecker::HighCardChecker() : HandChecker("High Card (Fallback)") {}
bool HighCardChecker::matches(const vector<Card>& cards) const {
    return !cards.empty();
}
PokerHand HighCardChecker::getPokerHand() const {
    return PokerHand::HighCard;
}
