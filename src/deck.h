#pragma once

#include <string>
#include <unordered_map>
#include "card.h"

class Deck {
private:
    std::string name_;
    std::unordered_map<std::string, Card> deck_;

public:
    Deck() = default;
    explicit Deck(const std::string& name) : name_(name) {}

    std::unordered_map<std::string, Card>& GetDeck();
    const std::unordered_map<std::string, Card>& GetDeck() const;

    size_t GetSizeDeck() const;
    std::string GetName() const;
    void AddCard(const std::string& q, const std::string& ans);
    void LoadCard(const std::string& q, const std::string& ans, const double status); //LoadCardFromFile
    void RemoveCard(const std::string& q);
    void ResetProgress();


    auto begin() const {return deck_.begin();}
    auto end() const {return deck_.end();}

    auto cbegin() const {return deck_.cbegin();}
    auto cend() const {return deck_.cend();}

    auto begin() {return deck_.begin();}
    auto end() {return deck_.end();}
};
