#include "WordUI.h"
#include <iostream>
#include <cctype>

WordUI::WordUI() : ConsoleUI<char>(3) {
    display_message("Welcome to Word Tic-Tac-Toe!");
    display_message("Form a valid 3-letter English word horizontally, vertically, or diagonally to win.");
}

array<shared_ptr<Player<char>>, 2> WordUI::setup_players() {
    string name1 = prompt_player_name("Player 1");
    PlayerType type1 = prompt_player_type(name1);

    shared_ptr<Player<char>> p1;
    if (type1 == PlayerType::HUMAN)
        p1 = make_shared<Player<char>>(name1, '1', PlayerType::HUMAN);
    else
        p1 = make_shared<RandomPlayer<char>>(name1, '1');

    string name2 = prompt_player_name("Player 2");
    PlayerType type2 = prompt_player_type(name2);

    shared_ptr<Player<char>> p2;
    if (type2 == PlayerType::HUMAN)
        p2 = make_shared<Player<char>>(name2, '2', PlayerType::HUMAN);
    else
        p2 = make_shared<RandomPlayer<char>>(name2, '2');

    return { p1, p2 };
}

optional<Move<char>> WordUI::get_human_move(const Player<char>& player) {
    int x, y;
    char ch;

    cout << player.get_name() << ", enter row (0-2), col (0-2), and letter (A-Z): ";
    cin >> x >> y >> ch;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }

    ch = toupper(ch);
    return Move<char>(x, y, ch);
}