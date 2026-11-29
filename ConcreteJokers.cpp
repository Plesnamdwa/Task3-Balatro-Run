#include "ConcreteJokers.h"
#include <iostream>
#include <chrono>

using namespace std;

// 1. Misprint Joker
MisprintJoker::MisprintJoker()
    : JokerCard("Misprint", "+0 to +23 Mult (random)") {
    auto now = static_cast<unsigned int>(chrono::high_resolution_clock::now().time_since_epoch().count());
    random_device rd;
    rng.seed(now ^ rd() ^ 0xA5A5A5A5u);
}

void MisprintJoker::onScoreCalculated(ScoreEvent& eventData) {
    cout << "   [" << name << "] Observed '" << eventData.handName
         << "' (Base Score: " << eventData.baseScore << ").\n";
}

int MisprintJoker::modifyScore([[maybe_unused]] int score, ScoreEvent& eventData) {
    uniform_int_distribution<int> multDist(0, 23);
    int bonusMult = multDist(rng);
    eventData.mult += bonusMult;
    int newScore = eventData.chips * eventData.mult;
    cout << "   [" << name << "] +" << bonusMult << " Mult -> "
         << eventData.chips << " Chips x " << eventData.mult << " Mult = " << newScore << "\n";
    return newScore;
}

// 2. Scary Face Joker
ScaryFaceJoker::ScaryFaceJoker()
    : JokerCard("Scary Face", "Played face cards give +30 Chips when scored") {}

void ScaryFaceJoker::onScoreCalculated(ScoreEvent& eventData) {
    cout << "   [" << name << "] Observed '" << eventData.handName
         << "' (Base Score: " << eventData.baseScore << ").\n";
}

int ScaryFaceJoker::modifyScore(int score, ScoreEvent& eventData) {
    int triggeredCount = 0;
    for (const auto& card : eventData.hand.getCards()) {
        if (card.isFaceCard(eventData.allCardsAreFace)) {
            eventData.chips += 30;
            triggeredCount++;
            cout << "   [" << name << "] Card [" << card.toString()
                 << "] -> +30 Chips (Chips: " << eventData.chips << ")\n";
        }
    }
    if (triggeredCount == 0) {
        return score;
    }
    return eventData.chips * eventData.mult;
}

// 3. Photograph Joker
PhotographJoker::PhotographJoker()
    : JokerCard("Photograph", "First played face card gives x2 Mult when scored") {}

void PhotographJoker::onScoreCalculated(ScoreEvent& eventData) {
    cout << "   [" << name << "] Observed '" << eventData.handName
         << "' (Base Score: " << eventData.baseScore << ").\n";
}

int PhotographJoker::modifyScore(int score, ScoreEvent& eventData) {
    for (const auto& card : eventData.hand.getCards()) {
        if (card.isFaceCard(eventData.allCardsAreFace) && !eventData.firstFaceScored) {
            eventData.firstFaceScored = true;
            eventData.mult *= 2;
            cout << "   [" << name << "] First face card [" << card.toString()
                 << "] -> x2 Mult (Mult: " << eventData.mult << ")\n";
            return eventData.chips * eventData.mult;
        }
    }
    return score;
}

// 4. Scholar Joker
ScholarJoker::ScholarJoker()
    : JokerCard("Scholar", "Played Aces give +20 Chips and +4 Mult when scored") {}

void ScholarJoker::onScoreCalculated(ScoreEvent& eventData) {
    cout << "   [" << name << "] Observed '" << eventData.handName
         << "' (Base Score: " << eventData.baseScore << ").\n";
}

int ScholarJoker::modifyScore(int score, ScoreEvent& eventData) {
    int triggeredCount = 0;
    for (const auto& card : eventData.hand.getCards()) {
        if (card.isAce()) {
            eventData.chips += 20;
            eventData.mult += 4;
            triggeredCount++;
            cout << "   [" << name << "] Card [" << card.toString()
                 << "] -> +20 Chips, +4 Mult (Chips: " << eventData.chips
                 << ", Mult: " << eventData.mult << ")\n";
        }
    }
    if (triggeredCount == 0) {
        return score;
    }
    return eventData.chips * eventData.mult;
}

// 5. Pareidolia Joker
PareidoliaJoker::PareidoliaJoker()
    : JokerCard("Pareidolia", "All cards are considered face cards") {}

void PareidoliaJoker::onScoreCalculated(ScoreEvent& eventData) {
    eventData.allCardsAreFace = true;
    cout << "   [" << name << "] Observed '" << eventData.handName
         << "' -> Passive active: all cards are considered face cards.\n";
}

// 6. Even Steven Joker
EvenStevenJoker::EvenStevenJoker()
    : JokerCard("Even Steven", "Played cards with even rank (2,4,6,8,10) give +4 Mult when scored") {}

void EvenStevenJoker::onScoreCalculated(ScoreEvent& eventData) {
    cout << "   [" << name << "] Observed '" << eventData.handName
         << "' (Base Score: " << eventData.baseScore << ").\n";
}

int EvenStevenJoker::modifyScore(int score, ScoreEvent& eventData) {
    int triggeredCount = 0;
    for (const auto& card : eventData.hand.getCards()) {
        if (card.isEvenRank()) {
            eventData.mult += 4;
            triggeredCount++;
            cout << "   [" << name << "] Card [" << card.toString()
                 << "] -> +4 Mult (Mult: " << eventData.mult << ")\n";
        }
    }
    if (triggeredCount == 0) {
        return score;
    }
    return eventData.chips * eventData.mult;
}

// 7. Odd Todd Joker
OddToddJoker::OddToddJoker()
    : JokerCard("Odd Todd", "Played cards with odd rank (A,3,5,7,9) give +31 Chips when scored") {}

void OddToddJoker::onScoreCalculated(ScoreEvent& eventData) {
    cout << "   [" << name << "] Observed '" << eventData.handName
         << "' (Base Score: " << eventData.baseScore << ").\n";
}

int OddToddJoker::modifyScore(int score, ScoreEvent& eventData) {
    int triggeredCount = 0;
    for (const auto& card : eventData.hand.getCards()) {
        if (card.isOddRank()) {
            eventData.chips += 31;
            triggeredCount++;
            cout << "   [" << name << "] Card [" << card.toString()
                 << "] -> +31 Chips (Chips: " << eventData.chips << ")\n";
        }
    }
    if (triggeredCount == 0) {
        return score;
    }
    return eventData.chips * eventData.mult;
}
