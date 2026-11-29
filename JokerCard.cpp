#include "JokerCard.h"
#include <utility>

using namespace std;

JokerCard::JokerCard(string jokerName, string jokerDesc)
    : name(move(jokerName)), description(move(jokerDesc)) {}

const string& JokerCard::getName() const {
    return name;
}

const string& JokerCard::getDescription() const {
    return description;
}

void JokerCard::onScoreCalculated([[maybe_unused]] ScoreEvent& eventData) {
    // Perilaku awal kosong pada base class sesuai materi Observer Pattern
}

int JokerCard::modifyScore(int score, [[maybe_unused]] ScoreEvent& eventData) {
    // Perilaku awal mengembalikan skor apa adanya
    return score;
}
