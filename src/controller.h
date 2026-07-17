#pragma once

#include "deck.h"
#include "parser.h"
#include <vector>

class Controller {
private:
    Deck& deck_;
    Parser& parser_;
    std::vector<std::string> unlearnedCardIndex_;
    size_t currentIndex_ = 0;

public:
    Controller(Deck& deck, Parser& parser);
    ~Controller(){
        SaveProgress();
    }

    void LoadUnlearnedCards();
    void SaveProgress();

    void Start();
    bool HasNext();
    void Advance();
    Card& GetCurrentCard();

    void onEasy();
    void onHard();
    void Reset();

    bool IsCardLearned(const Card& card) const;
    bool HasUnlearnedCards() const;
};

