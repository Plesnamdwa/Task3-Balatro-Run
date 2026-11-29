#pragma once

#include <random>
#include "JokerCard.h"

// 1. Misprint: Menambahkan +0 hingga +23 Mult secara acak
class MisprintJoker : public JokerCard {
private:
    std::mt19937 rng;

public:
    MisprintJoker();
    void onScoreCalculated(ScoreEvent& eventData) override;
    int modifyScore(int score, ScoreEvent& eventData) override;
};

// 2. Scary Face: Memainkan face card memberikan +30 Chips saat scoring
class ScaryFaceJoker : public JokerCard {
public:
    ScaryFaceJoker();
    void onScoreCalculated(ScoreEvent& eventData) override;
    int modifyScore(int score, ScoreEvent& eventData) override;
};

// 3. Photograph: Face card pertama yang dimainkan memberikan x2 Mult saat scoring
class PhotographJoker : public JokerCard {
public:
    PhotographJoker();
    void onScoreCalculated(ScoreEvent& eventData) override;
    int modifyScore(int score, ScoreEvent& eventData) override;
};

// 4. Scholar: Memainkan Aces memberikan +20 Chips dan +4 Mult saat scoring
class ScholarJoker : public JokerCard {
public:
    ScholarJoker();
    void onScoreCalculated(ScoreEvent& eventData) override;
    int modifyScore(int score, ScoreEvent& eventData) override;
};

// 5. Pareidolia: Semua kartu dianggap sebagai face card
class PareidoliaJoker : public JokerCard {
public:
    PareidoliaJoker();
    void onScoreCalculated(ScoreEvent& eventData) override;
};

// 6. Even Steven: Kartu ber-rank genap (2,4,6,8,10) memberikan +4 Mult saat scoring
class EvenStevenJoker : public JokerCard {
public:
    EvenStevenJoker();
    void onScoreCalculated(ScoreEvent& eventData) override;
    int modifyScore(int score, ScoreEvent& eventData) override;
};

// 7. Odd Todd: Kartu ber-rank ganjil (A,3,5,7,9) memberikan +31 Chips saat scoring
class OddToddJoker : public JokerCard {
public:
    OddToddJoker();
    void onScoreCalculated(ScoreEvent& eventData) override;
    int modifyScore(int score, ScoreEvent& eventData) override;
};
