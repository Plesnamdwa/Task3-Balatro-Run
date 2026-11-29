#include "ChosenHand.h"
#include <iostream>
#include <algorithm>
#include <numeric>
#include <random>
#include <chrono>
#include <unordered_set>

using namespace std;

bool ChosenHand::addCard(const Card& card) {
    if (selectedCards.size() >= MAX_CARDS) {
        return false;
    }
    selectedCards.push_back(card);
    return true;
}

void ChosenHand::selectFromHand(const Hand& hand, size_t count) {
    clear();
    if (hand.cards.empty() || count == 0) {
        return;
    }

    size_t targetCount = min({count, MAX_CARDS, hand.cards.size()});

    vector<size_t> indices(hand.cards.size());
    iota(indices.begin(), indices.end(), 0);

    static mt19937 selectorRng(
        static_cast<unsigned int>(chrono::high_resolution_clock::now().time_since_epoch().count()) ^
        random_device{}() ^
        0x9E3779B9u
    );
    shuffle(indices.begin(), indices.end(), selectorRng);

    for (size_t i = 0; i < targetCount; ++i) {
        addCard(hand.cards[indices[i]]);
    }
}

bool ChosenHand::selectByIndices(const Hand& hand, const vector<size_t>& indices) {
    clear();
    if (indices.empty() || indices.size() > MAX_CARDS) {
        return false;
    }

    unordered_set<size_t> seen;
    for (size_t idx : indices) {
        if (idx >= hand.cards.size() || !seen.insert(idx).second) {
            clear();
            return false;
        }
        addCard(hand.cards[idx]);
    }
    return isValid();
}

void ChosenHand::clear() {
    selectedCards.clear();
}

const vector<Card>& ChosenHand::getCards() const {
    return selectedCards;
}

size_t ChosenHand::size() const {
    return selectedCards.size();
}

bool ChosenHand::isValid() const {
    return !selectedCards.empty() && selectedCards.size() <= MAX_CARDS;
}

void ChosenHand::display() const {
    cout << "   ChosenHand (" << selectedCards.size() << "/" << MAX_CARDS << " cards): ";
    for (size_t i = 0; i < selectedCards.size(); ++i) {
        cout << "[" << selectedCards[i].toString() << "]";
        if (i + 1 < selectedCards.size()) {
            cout << ", ";
        }
    }
    cout << "\n";
}
