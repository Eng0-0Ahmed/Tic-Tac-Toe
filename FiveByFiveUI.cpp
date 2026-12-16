#include "FiveByFiveUI.h"
#include <iostream>

FiveByFiveUI::FiveByFiveUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> FiveByFiveUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    char sym[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        string name = prompt_player_name("Player " + to_string(i + 1));

        if (prompt_player_type(name) == PlayerType::HUMAN)
            players[i] = make_shared<Player<char>>(name, sym[i], PlayerType::HUMAN);
        else
            players[i] = make_shared<RandomPlayer<char>>(name, sym[i]);
    }
    return players;
}

optional<Move<char>> FiveByFiveUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-4): ";

    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(1000, '\n');
        return nullopt;
    }
    return Move<char>(x, y, player.get_symbol());
}