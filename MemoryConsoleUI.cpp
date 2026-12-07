#include "MemoryConsoleUI.h"
using namespace std;
using namespace bgf;

MemoryConsoleUI::MemoryConsoleUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> MemoryConsoleUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    string labels[2] = { "Player X", "Player O" };
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        string name = prompt_player_name(labels[i]);
        PlayerType type = prompt_player_type(labels[i]);

        if (type == PlayerType::HUMAN) {
            players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
        else if (type == PlayerType::RANDOM) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            cout << "Smart AI is not available yet. Using Random Computer instead.\n";
            players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
        }
    }

    return players;
}

optional<Move<char>> MemoryConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 2): ";

    if (!(cin >> x >> y)) {
        if (cin.eof()) {
            exit(0);
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(x, y, player.get_symbol());
}