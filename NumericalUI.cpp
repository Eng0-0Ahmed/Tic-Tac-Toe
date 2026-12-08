#include "NumericalUI.h"

#include <iostream>
#include <limits>

NumericalUI::NumericalUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2>
NumericalUI::setup_players() {
    std::string name1;
    std::string name2;

    std::cout << "\nEnter Player 1 name: ";
    std::getline(std::cin >> std::ws, name1);

    std::cout << "Enter Player 2 name: ";
    std::getline(std::cin >> std::ws, name2);

    auto player1 = std::make_shared<bgf::Player<int>>(
        name1, 1, bgf::PlayerType::HUMAN
    );

    auto player2 = std::make_shared<bgf::Player<int>>(
        name2, 2, bgf::PlayerType::HUMAN
    );

    return {player1, player2};
}

std::optional<bgf::Move<int>>
NumericalUI::get_human_move(const bgf::Player<int>& player) {
    int row;
    int column;
    int number;

    while (true) {
        std::cout << "\n" << player.get_name() << ", enter your move.\n";

        std::cout << "Row (0-2): ";
        if (!(std::cin >> row)) {
            std::cout << "Invalid input. Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        std::cout << "Column (0-2): ";
        if (!(std::cin >> column)) {
            std::cout << "Invalid input. Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        std::cout << "Number to place: ";
        if (!(std::cin >> number)) {
            std::cout << "Invalid input. Enter a number.\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

        if (row < 0 || row > 2 || column < 0 || column > 2) {
            std::cout << "Invalid position. Rows and columns must be 0, 1, or 2.\n";
            continue;
        }

        if (number < 1 || number > 9) {
            std::cout << "Choose a number between 1 and 9.\n";
            continue;
        }

        if (number % 2 != player.get_symbol() % 2) {
            if (player.get_symbol() == 1) {
                std::cout << "You must choose an ODD number.\n";
            } else {
                std::cout << "You must choose an EVEN number.\n";
            }
            continue;
        }

        const bgf::Board<int>* board = player.get_board_ptr();

        if (board == nullptr) {
            std::cout << "Board is not connected to the player.\n";
            return std::nullopt;
        }

        const auto valid_moves = board->get_valid_moves(player.get_symbol());
        bool valid_move = false;

        for (const auto& move : valid_moves) {
            if (move.get_x() == row &&
                move.get_y() == column &&
                move.get_symbol() == number) {
                valid_move = true;
                break;
            }
        }

        if (!valid_move) {
            std::cout << "That move is not allowed. The cell may be occupied "
                         "or the number may already have been used. Try again.\n";
            continue;
        }

        return bgf::Move<int>(row, column, number);
    }
}
