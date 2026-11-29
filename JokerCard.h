#pragma once

#include <string>
#include "ScoreEvent.h"

class JokerCard {
protected:
    std::string name;
    std::string description;

public:
    JokerCard(std::string jokerName, std::string jokerDesc);
    virtual ~JokerCard() = default;

    const std::string& getName() const;
    const std::string& getDescription() const;

    virtual void onScoreCalculated(ScoreEvent& eventData);
    virtual int modifyScore(int score, ScoreEvent& eventData);
};
