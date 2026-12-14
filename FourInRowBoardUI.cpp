#include "FourInRowBoardUI.h"
#include <iostream>
#include <limits>

FourInRowBoardUI::FourInRowBoardUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInRowBoardUI::setup_players() {
auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
    std::string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);

    switch (type) {
    case bgf::PlayerType::AI:
    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    case bgf::PlayerType::HUMAN:
    default:
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }
    };

return {
    create_player("Player X", 'X'),
    create_player("Player O", 'O')
};
}


std::optional<bgf::Move<char>> FourInRowBoardUI::get_human_move(const bgf::Player<char>& player) {
    int column;

    while (true) {
        std::cout << "Column (0-7): ";
        if (!(std::cin >> column)) {
            std::cout << "Invalid input. Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        if (column < 0 || column > 6) {
            std::cout << "Invalid position.\n";
            continue;
        }

        const bgf::Board<char>* board = player.get_board_ptr();

        if (board == nullptr) {
            std::cout << "Board is not connected to the player.\n";
            return std::nullopt;
        }
        for (const auto& move : board->get_valid_moves(player.get_symbol())) {
            if (move.get_y() == column) {
                return move;
            }
        }
        std::cout << "Column " << column << " is full. Choose another column.\n";
    }
}