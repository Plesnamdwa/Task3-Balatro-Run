#include "HandPlayer.h"
#include <iostream>

using namespace std;

ChosenHand HandPlayer::playHand(const Hand& hand) {
    cout << "[STEP 2: HAND PLAYER]\n";
    cout << "   Selecting up to " << ChosenHand::MAX_CARDS
         << " cards automatically from Hand (" << hand.cards.size() << " available)...\n";

    ChosenHand chosen;
    chosen.selectFromHand(hand, ChosenHand::MAX_CARDS);
    chosen.display();
    cout << "\n";

    return chosen;
}
