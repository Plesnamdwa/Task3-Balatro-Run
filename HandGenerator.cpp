#include "HandGenerator.h"
#include <iostream>
#include <chrono>
#include <array>

using namespace std;

HandGenerator::HandGenerator() {
    auto now = static_cast<unsigned int>(chrono::high_resolution_clock::now().time_since_epoch().count());
    random_device rd;
    rng.seed(now ^ rd());
}

Hand HandGenerator::generateHand(int handSize) {
    cout << "[STEP 1: HAND GENERATOR]\n";
    cout << "   Generating " << handSize << " random cards...\n";

    static constexpr array<char, 4> suits = {'H', 'D', 'C', 'S'};
    uniform_int_distribution<int> rankDist(2, 14);
    uniform_int_distribution<size_t> suitDist(0, suits.size() - 1);

    Hand hand;
    hand.cards.reserve(static_cast<size_t>(handSize));

    for (int i = 0; i < handSize; ++i) {
        Card card{rankDist(rng), suits[suitDist(rng)]};
        hand.cards.push_back(card);
        cout << "   [" << (i + 1) << "] " << card.toString() << "\n";
    }
    cout << "\n";

    return hand;
}
