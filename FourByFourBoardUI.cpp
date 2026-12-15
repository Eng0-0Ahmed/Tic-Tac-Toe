#include "FourByFourBoardUI.h"
#include <iostream>
#include <limits>

FourByFourBoardUI::FourByFourBoardUI()
    : bgf::ConsoleUI<char>(4) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourBoardUI::setup_players() {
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
FourByFourBoardUI::get_human_move(const bgf::Player<char>& player) {
    int from_row, from_column;
    int to_row, to_column;

    while (true) {
        std::cout << "Source row (0-3): ";
        if (!(std::cin >> from_row)) {
            std::cout << "Invalid input. Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        std::cout << "Source column (0-3): ";
        if (!(std::cin >> from_column)) {
            std::cout << "Invalid input. Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        std::cout << "Destination row (0-3): ";
        if (!(std::cin >> to_row)) {
            std::cout << "Invalid input. Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        std::cout << "Destination column (0-3): ";
        if (!(std::cin >> to_column)) {
            std::cout << "Invalid input. Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        if (from_row < 0 || from_row > 3 ||
            from_column < 0 || from_column > 3 ||
            to_row < 0 || to_row > 3 ||
            to_column < 0 || to_column > 3) {
            std::cout << "Invalid position. Rows and columns must be 0, 1, 2, or 3.\n";
            continue;
        }

        const bgf::Board<char>* board = player.get_board_ptr();

        if (board == nullptr) {
            std::cout << "Board is not connected to the player.\n";
            return std::nullopt;
        }

        return bgf::Move<char>(
            to_row, to_column, player.get_symbol(),
            from_row, from_column
        );
    }
}
