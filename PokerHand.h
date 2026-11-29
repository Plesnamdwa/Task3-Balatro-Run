#pragma once

#include <string>

enum class PokerHand {
    FlushFive,
    FlushHouse,
    FiveOfAKind,
    StraightFlush,
    FourOfAKind,
    FullHouse,
    Flush,
    Straight,
    ThreeOfAKind,
    TwoPair,
    Pair,
    HighCard,
    Unknown
};

inline std::string pokerHandToString(PokerHand hand) {
    switch (hand) {
        case PokerHand::FlushFive:     return "Flush Five";
        case PokerHand::FlushHouse:    return "Flush House";
        case PokerHand::FiveOfAKind:   return "Five of a Kind";
        case PokerHand::StraightFlush: return "Straight Flush";
        case PokerHand::FourOfAKind:   return "Four of a Kind";
        case PokerHand::FullHouse:     return "Full House";
        case PokerHand::Flush:         return "Flush";
        case PokerHand::Straight:      return "Straight";
        case PokerHand::ThreeOfAKind:  return "Three of a Kind";
        case PokerHand::TwoPair:       return "Two Pair";
        case PokerHand::Pair:          return "Pair";
        case PokerHand::HighCard:      return "High Card";
        default:                       return "Unknown";
    }
}
