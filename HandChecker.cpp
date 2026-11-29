#include "HandChecker.h"
#include <iostream>
#include <algorithm>
#include <utility>

using namespace std;

HandChecker::HandChecker(string name) : checkerName(move(name)) {}

void HandChecker::setNext(HandChecker* next) {
    nextChecker = next;
}

string HandChecker::getName() const {
    return checkerName;
}

PokerHand HandChecker::check(const ChosenHand& chosenHand, int step) const {
    const vector<Card>& cards = chosenHand.getCards();
    cout << "   [Step " << step << "] Evaluating " << checkerName << "... ";

    if (matches(cards)) {
        cout << "-> [MATCH! Kombinasi Terpenuhi]\n";
        return getPokerHand();
    }

    cout << "-> [NO] -> Lanjut ke Checker berikutnya\n";

    if (nextChecker != nullptr) {
        return nextChecker->check(chosenHand, step + 1);
    }

    cout << "   [End of Chain] Tidak ada checker tersisa.\n";
    return PokerHand::Unknown;
}

map<int, int> HandChecker::getRankFrequencies(const vector<Card>& cards) const {
    map<int, int> freqs;
    for (const auto& card : cards) {
        freqs[card.rank]++;
    }
    return freqs;
}

map<char, int> HandChecker::getSuitFrequencies(const vector<Card>& cards) const {
    map<char, int> freqs;
    for (const auto& card : cards) {
        freqs[card.suit]++;
    }
    return freqs;
}

bool HandChecker::isFlush(const vector<Card>& cards) const {
    if (cards.size() < 5) {
        return false;
    }
    auto suitFreqs = getSuitFrequencies(cards);
    for (const auto& entry : suitFreqs) {
        if (entry.second >= 5) {
            return true;
        }
    }
    return false;
}

bool HandChecker::isStraight(const vector<Card>& cards) const {
    if (cards.size() < 5) {
        return false;
    }
    vector<int> vals;
    vals.reserve(cards.size());
    for (const auto& card : cards) {
        vals.push_back(card.rank);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());

    if (vals.size() != 5) {
        return false;
    }

    bool normalStraight = true;
    for (size_t i = 0; i < 4; ++i) {
        if (vals[i + 1] - vals[i] != 1) {
            normalStraight = false;
            break;
        }
    }
    if (normalStraight) {
        return true;
    }

    // Ace-low straight (A-2-3-4-5 -> 2, 3, 4, 5, 14)
    if (vals[0] == 2 && vals[1] == 3 && vals[2] == 4 && vals[3] == 5 && vals[4] == 14) {
        return true;
    }

    return false;
}

bool HandChecker::hasRankCount(const vector<Card>& cards, int requiredCount) const {
    auto rankFreqs = getRankFrequencies(cards);
    for (const auto& entry : rankFreqs) {
        if (entry.second >= requiredCount) {
            return true;
        }
    }
    return false;
}

bool HandChecker::isFullHouseRanks(const vector<Card>& cards) const {
    auto rankFreqs = getRankFrequencies(cards);
    int threeOrMoreCount = 0;
    int twoCount = 0;
    for (const auto& entry : rankFreqs) {
        if (entry.second >= 3) {
            threeOrMoreCount++;
        } else if (entry.second == 2) {
            twoCount++;
        }
    }
    return (threeOrMoreCount >= 1 && twoCount >= 1) || (threeOrMoreCount >= 2);
}
