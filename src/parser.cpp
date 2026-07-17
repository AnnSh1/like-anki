#include <filesystem>
#include <fstream>
#include "parser.h"

void Parser::SaveDeck(const Deck& deck) {
    if (!std::filesystem::exists("cards")) {
        std::filesystem::create_directory("cards");
    }
    std::string deck_name = deck.GetName();
    std::string name_file = "cards/" + deck_name + ".txt";
    std::ofstream file(name_file);


    for (const auto& [id, card] : deck.GetDeck()) {
        file << card.GetQuestion() << " |";
        file << card.GetAnswer() << " |";
        file << card.GetStatus() << "\n";
    }
}

Deck Parser::LoadDeck(const std::string& deck_name) {
    std::string name_file = "cards/" + deck_name + ".txt";
    std::ifstream file(name_file);
    Deck deck(deck_name);

    std::string question, answer;
    double status;
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::getline(ss, question, '|');
        std::getline(ss, answer, '|');
        ss >> status;
        deck.LoadCard(question, answer, status);
    }
    return deck;
}

std::vector<std::string> Parser::GetDeckList() {
    if (!std::filesystem::exists("cards")) {
        try {
            std::filesystem::create_directory("cards");
        } catch (...) {
            return {};
        }
    }
    std::vector<std::string> list;
    auto folder = std::filesystem::directory_iterator("cards");
    for (const auto& file : folder) {
        if (file.is_regular_file() && file.path().extension() == ".txt") {
            std::string card_name = file.path().stem().string();
            list.push_back(card_name);
        }
    }
    return list;
}

void Parser::DeleteDeck(const std::string& deck_name) {
    if (std::filesystem::exists("cards/" + deck_name + ".txt")) {
        std::filesystem::remove("cards/" + deck_name + ".txt");
    }
}
