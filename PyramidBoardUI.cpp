#include "PyramidBoardUI.h"
#include <iostream>
#include <limits>

PyramidBoardUI::PyramidBoardUI()
    : bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidBoardUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::AI:
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
PyramidBoardUI::get_human_move(const bgf::Player<char>& player) {
    int row, column;

    while (true) {
        std::cout << "Row (0-2): ";
        if (!(std::cin >> row)) {
            std::cout << "Invalid input. Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        std::cout << "Column (0-4): ";
        if (!(std::cin >> column)) {
            std::cout << "Invalid input. Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        if (row < 0 || row > 2 || column < 0 || column > 4) {
            std::cout << "Invalid position. Check the row and column ranges.\n";
            continue;
        }

        bool playable =
            (row == 0 && column == 2) ||
            (row == 1 && column >= 1 && column <= 3) ||
            (row == 2);

        if (!playable) {
            std::cout << "That position is outside the pyramid.\n";
            continue;
        }

        const bgf::Board<char>* board = player.get_board_ptr();
        if (board == nullptr) {
            std::cout << "Board is not connected to the player.\n";
            return std::nullopt;
        }

        return bgf::Move<char>(row, column, player.get_symbol());
    }
}
