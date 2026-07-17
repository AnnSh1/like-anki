#include "deck.h"

std::unordered_map<std::string, Card>& Deck::GetDeck() {
    return deck_;
}

const std::unordered_map<std::string, Card>& Deck::GetDeck() const {
    return deck_;
}

std::string Deck::GetName() const {
    return name_;
}

size_t Deck::GetSizeDeck() const {
    return deck_.size();
}

void Deck::AddCard(const std::string& q, const std::string& ans) {
    deck_.emplace(q, Card(q, ans));
}

void Deck::LoadCard(const std::string& q, const std::string& ans, const double status) {
    deck_.emplace(q, Card(q, ans, status));
}

void Deck::RemoveCard(const std::string& q) {
    deck_.erase(q);
}

void Deck::ResetProgress() {
    for (auto& [id, card] : deck_) {
        card.ResetStatus();
    }
}
