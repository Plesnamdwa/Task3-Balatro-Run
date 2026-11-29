#include "ConcreteCheckers.h"
#include "JokerGenerator.h"
#include "GameManager.h"

int main() {
    // 1. Inisialisasi seluruh 12 kombinasi checker Balatro
    FlushFiveChecker flushFiveChecker;
    FlushHouseChecker flushHouseChecker;
    FiveOfAKindChecker fiveKindChecker;
    StraightFlushChecker straightFlushChecker;
    FourOfAKindChecker fourKindChecker;
    FullHouseChecker fullHouseChecker;
    FlushChecker flushChecker;
    StraightChecker straightChecker;
    ThreeOfAKindChecker threeKindChecker;
    TwoPairChecker twoPairChecker;
    PairChecker pairChecker;
    HighCardChecker highCardChecker;

    // 2. Menyambungkan rantai Chain of Responsibility (prioritas tertinggi ke terendah)
    flushFiveChecker.setNext(&flushHouseChecker);
    flushHouseChecker.setNext(&fiveKindChecker);
    fiveKindChecker.setNext(&straightFlushChecker);
    straightFlushChecker.setNext(&fourKindChecker);
    fourKindChecker.setNext(&fullHouseChecker);
    fullHouseChecker.setNext(&flushChecker);
    flushChecker.setNext(&straightChecker);
    straightChecker.setNext(&threeKindChecker);
    threeKindChecker.setNext(&twoPairChecker);
    twoPairChecker.setNext(&pairChecker);
    pairChecker.setNext(&highCardChecker);

    // 3. Buat GameManager dengan dependency chain checker & target blind 300
    GameManager gameManager(&flushFiveChecker, 300);

    // 4. Tentukan 3-5 kartu Joker acak dan daftarkan ke GameManager (Observer Pattern)
    JokerGenerator jokerGenerator;
    auto playerJokers = jokerGenerator.generateJokers(3, 5);
    for (const auto& joker : playerJokers) {
        gameManager.addJoker(joker.get());
    }

    // 5. Jalankan sesi permainan
    gameManager.runSession();

    return 0;
}
