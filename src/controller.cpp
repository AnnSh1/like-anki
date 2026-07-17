#include "controller.h"


Controller::Controller(Deck& deck, Parser& parser)
    : deck_(deck), parser_(parser) {}

bool Controller::IsCardLearned(const Card& card) const {
    return card.GetStatus() >= 1.0;
}

bool Controller::HasUnlearnedCards() const {
    for (const auto& [id, card] : deck_) {
        if (card.GetStatus() < 1.0)
            return true;
    }
    return false;
}

void Controller::Start() {
    LoadUnlearnedCards();
}

void Controller::LoadUnlearnedCards() {
    unlearnedCardIndex_.clear();
    for (const auto& [id, card] : deck_) {
        if (!IsCardLearned(card)) {
            unlearnedCardIndex_.push_back(id);
        }
    }
    currentIndex_ = 0;
}

bool Controller::HasNext(){
    return currentIndex_ < unlearnedCardIndex_.size();
}

Card& Controller::GetCurrentCard() {
    return deck_.GetDeck().at(unlearnedCardIndex_[currentIndex_]);
}


void Controller::SaveProgress() {
    parser_.SaveDeck(deck_);
}

void Controller::onEasy() {
    if (!HasNext()) return;
    Card& card = GetCurrentCard();
    card.ChangeStatus(0.2);
    Advance();
}

void Controller::onHard() {
    if (!HasNext()) return;
    Card& card = GetCurrentCard();
    card.ChangeStatus(-0.2);
    Advance();
}

void Controller::Advance() {
    currentIndex_++;

    if (currentIndex_ >= unlearnedCardIndex_.size()) {
        if (!HasUnlearnedCards()) {
            return;
        }
        LoadUnlearnedCards();
        currentIndex_ = 0;
    }
}

void Controller::Reset() {
    for (auto& [id, card] : deck_) {
        card.ResetStatus();
    }
    LoadUnlearnedCards();
    SaveProgress();
}
