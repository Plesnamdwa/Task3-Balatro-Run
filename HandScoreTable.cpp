#include "HandScoreTable.h"

using namespace std;

HandScoreTable::HandScoreTable() {
    chipsTable = {
        {PokerHand::FlushFive,     160},
        {PokerHand::FlushHouse,    140},
        {PokerHand::FiveOfAKind,   120},
        {PokerHand::StraightFlush, 100},
        {PokerHand::FourOfAKind,    60},
        {PokerHand::FullHouse,      40},
        {PokerHand::Flush,          35},
        {PokerHand::Straight,       30},
        {PokerHand::ThreeOfAKind,   30},
        {PokerHand::TwoPair,        20},
        {PokerHand::Pair,           10},
        {PokerHand::HighCard,        5},
        {PokerHand::Unknown,         0}
    };

    multiplierTable = {
        {PokerHand::FlushFive,     16},
        {PokerHand::FlushHouse,    14},
        {PokerHand::FiveOfAKind,   12},
        {PokerHand::StraightFlush,  8},
        {PokerHand::FourOfAKind,    7},
        {PokerHand::FullHouse,      4},
        {PokerHand::Flush,          4},
        {PokerHand::Straight,       4},
        {PokerHand::ThreeOfAKind,   3},
        {PokerHand::TwoPair,        2},
        {PokerHand::Pair,           2},
        {PokerHand::HighCard,       1},
        {PokerHand::Unknown,        1}
    };
}

int HandScoreTable::getChips(PokerHand hand) const {
    auto it = chipsTable.find(hand);
    return (it != chipsTable.end()) ? it->second : 0;
}

int HandScoreTable::getMultiplier(PokerHand hand) const {
    auto it = multiplierTable.find(hand);
    return (it != multiplierTable.end()) ? it->second : 1;
}

void HandScoreTable::upgradeChips(PokerHand hand, int amount) {
    chipsTable[hand] += amount;
}

void HandScoreTable::upgradeMultiplier(PokerHand hand, int amount) {
    multiplierTable[hand] += amount;
}
