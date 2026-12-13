#include "SUSBoardUI.h"
#include <iostream>
#include <limits>

SUSBoardUI::SUSBoardUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSBoardUI::setup_players() {
auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
    std::string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);

    switch (type) {
    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    case bgf::PlayerType::HUMAN:
    default:
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }
    };

return {
    create_player("Player S", 'S'),
    create_player("Player U", 'U')
};
}


std::optional<bgf::Move<char>> SUSBoardUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and colum (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}