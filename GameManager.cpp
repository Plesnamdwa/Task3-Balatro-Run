#include "GameManager.h"
#include <iostream>

using namespace std;

GameManager::GameManager(HandChecker* checkerChain, int blindTarget)
    : scoringRule(checkerChain, &scoreTable),
      blindRule(blindTarget),
      rewardRule(4) {}

void GameManager::addJoker(JokerCard* joker) {
    if (joker != nullptr) {
        jokers.push_back(joker);
    }
}

HandScoreTable& GameManager::getScoreTable() {
    return scoreTable;
}

void GameManager::notifyAllObservers(ScoreEvent& eventData) {
    cout << "[STEP 5: NOTIFY ALL OBSERVERS]\n";
    if (jokers.empty()) {
        cout << "   (No Jokers registered)\n\n";
        return;
    }

    for (JokerCard* joker : jokers) {
        joker->onScoreCalculated(eventData);
    }
    cout << "\n";
}

void GameManager::runSession() {
    cout << "=== Run Started ===\n\n";

    // 1. Siapkan kartu
    Hand hand = handGenerator.generateHand();

    // 2. Mainkan kartu
    ChosenHand chosenHand = handPlayer.playHand(hand);

    // 3. Hitung skor dasar (Chain Checker + HandScoreTable)
    ScoreResult result = scoringRule.getBaseScore(chosenHand);

    // 4. Siapkan informasi ScoreEvent
    ScoreEvent eventData;
    eventData.hand = chosenHand;
    eventData.pokerHand = result.pokerHand;
    eventData.handName = result.handName;
    eventData.baseChips = result.baseChips;
    eventData.cardChipsSum = result.cardChipsSum;
    eventData.chips = result.baseChips + result.cardChipsSum;
    eventData.mult = result.baseMult;
    eventData.baseScore = result.baseScore;

    cout << "[STEP 4: SCORE EVENT]\n";
    cout << "   Event packaged -> hand (" << eventData.hand.size() << " cards), pokerHand: "
         << eventData.handName << ", baseScore: " << eventData.baseScore << "\n\n";

    // 5. Kirim pemberitahuan ke semua Joker yang terdaftar
    notifyAllObservers(eventData);

    // 6. Terapkan efek Joker sesuai urutan pendaftaran
    cout << "[STEP 6: MODIFY SCORE BY JOKERS]\n";
    cout << "   Initial Score: " << eventData.chips << " Chips x " << eventData.mult
         << " Mult = " << result.baseScore << "\n";
    int score = result.baseScore;
    for (JokerCard* joker : jokers) {
        score = joker->modifyScore(score, eventData);
    }
    cout << "   Final Score After Jokers: " << eventData.chips << " Chips x "
         << eventData.mult << " Mult = " << score << "\n\n";

    // 7. Periksa kemenangan
    bool win = blindRule.checkBlind(score);

    // 8. Hitung hadiah
    int reward = rewardRule.earnMoney(win, score);

    cout << "Money gained: $" << reward << "\n";
    cout << "=== Run Ended ===\n";
}
