#pragma once

#include <string>

struct Card {
    int rank;  // 2..10, 11=J, 12=Q, 13=K, 14=A
    char suit; // 'H'=Hearts, 'D'=Diamonds, 'C'=Clubs, 'S'=Spades

    int getChipValue() const {
        if (rank == 14) return 11;
        if (rank >= 11 && rank <= 13) return 10;
        return rank;
    }

    std::string getRankString() const {
        if (rank == 14) return "A";
        if (rank == 13) return "K";
        if (rank == 12) return "Q";
        if (rank == 11) return "J";
        return std::to_string(rank);
    }

    std::string getSuitName() const {
        switch (suit) {
            case 'H': return "Hearts";
            case 'D': return "Diamonds";
            case 'C': return "Clubs";
            case 'S': return "Spades";
            default:  return "Unknown";
        }
    }

    std::string toString() const {
        return getRankString() + " of " + getSuitName() + " (" + std::to_string(getChipValue()) + " pts)";
    }

    bool isFaceCard(bool allCardsAreFace = false) const {
        return allCardsAreFace || (rank >= 11 && rank <= 13);
    }

    bool isAce() const {
        return rank == 14;
    }

    bool isEvenRank() const {
        return rank >= 2 && rank <= 10 && (rank % 2 == 0);
    }

    bool isOddRank() const {
        return rank == 14 || (rank >= 3 && rank <= 9 && (rank % 2 == 1));
    }
};
