#include "JokerGenerator.h"
#include "ConcreteJokers.h"
#include <iostream>
#include <algorithm>
#include <numeric>
#include <chrono>

using namespace std;

JokerGenerator::JokerGenerator() {
    auto now = static_cast<unsigned int>(chrono::high_resolution_clock::now().time_since_epoch().count());
    random_device rd;
    rng.seed(now ^ rd() ^ 0x5A5A5A5Au);
}

unique_ptr<JokerCard> JokerGenerator::createJokerByIndex(int idx) const {
    switch (idx) {
        case 0: return make_unique<MisprintJoker>();
        case 1: return make_unique<ScaryFaceJoker>();
        case 2: return make_unique<PhotographJoker>();
        case 3: return make_unique<ScholarJoker>();
        case 4: return make_unique<PareidoliaJoker>();
        case 5: return make_unique<EvenStevenJoker>();
        case 6: return make_unique<OddToddJoker>();
        default: return make_unique<MisprintJoker>();
    }
}

vector<unique_ptr<JokerCard>> JokerGenerator::generateJokers(int minCount, int maxCount) {
    int low = max(1, minCount);
    int high = min(TOTAL_VARIANTS, max(low, maxCount));

    uniform_int_distribution<int> countDist(low, high);
    int targetCount = countDist(rng);

    vector<int> indices(TOTAL_VARIANTS);
    iota(indices.begin(), indices.end(), 0);
    shuffle(indices.begin(), indices.end(), rng);

    vector<unique_ptr<JokerCard>> generated;
    generated.reserve(static_cast<size_t>(targetCount));

    cout << "[JOKER SETUP]\n";
    cout << "   Player received " << targetCount << " random Jokers:\n";
    for (int i = 0; i < targetCount; ++i) {
        auto joker = createJokerByIndex(indices[i]);
        cout << "   [" << (i + 1) << "] " << joker->getName()
             << " - " << joker->getDescription() << "\n";
        generated.push_back(move(joker));
    }
    cout << "\n";

    return generated;
}
