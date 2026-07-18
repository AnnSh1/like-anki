#include <filesystem>
#include <fstream>
#include "parser.h"
#include "json.h"
#include "json_builder.h"

void Parser::SaveDeck(const Deck& deck) {
    if (!std::filesystem::exists("cards")) {
        std::filesystem::create_directory("cards");
    }

    json::Builder builder;
    builder.StartArray();

    for (const auto& [id, card] : deck) {
        builder.StartDict()
            .Key("question").Value(card.GetQuestion())
            .Key("answer").Value(card.GetAnswer())
            .Key("status").Value(card.GetStatus()).EndDict();
    }

    builder.EndArray();
    json::Document doc(builder.Build());

    std::string name_file = "cards/" + deck.GetName() + ".json";
    std::ofstream file(name_file);
    json::Print(doc, file);
}

Deck Parser::LoadDeck(const std::string& deck_name) {
    std::string name_file = "cards/" + deck_name + ".json";
    std::ifstream file(name_file);
    if (!file.is_open()) {
        return Deck(deck_name);
    }

    json::Document doc = json::Load(file);
    const auto& root = doc.GetRoot();
    Deck deck(deck_name);

    if (root.IsArray()) {
        for (const auto& node : root.AsArray()) {
            const auto& dict = node.AsDict();
            std::string question = dict.at("question").AsString();
            std::string answer = dict.at("answer").AsString();
            double status = dict.at("status").AsDouble();
            deck.LoadCard(question, answer, status);
        }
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
        if (file.is_regular_file() && file.path().extension() == ".json") {
            std::string card_name = file.path().stem().string();
            list.push_back(card_name);
        }
    }
    return list;
}

void Parser::DeleteDeck(const std::string& deck_name) {
    if (std::filesystem::exists("cards/" + deck_name + ".json")) {
        std::filesystem::remove("cards/" + deck_name + ".json");
    }
}
