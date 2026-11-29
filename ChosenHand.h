#pragma once

#include <vector>
#include <cstddef>
#include "Card.h"
#include "Hand.h"

class ChosenHand {
private:
    std::vector<Card> selectedCards;

public:
    static constexpr std::size_t MAX_CARDS = 5;

    ChosenHand() = default;

    bool addCard(const Card& card);
    void selectFromHand(const Hand& hand, std::size_t count = MAX_CARDS);
    bool selectByIndices(const Hand& hand, const std::vector<std::size_t>& indices);
    void clear();

    const std::vector<Card>& getCards() const;
    std::size_t size() const;
    bool isValid() const;
    void display() const;
};
