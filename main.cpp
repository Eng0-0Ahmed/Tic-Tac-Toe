#include <iostream>
#include <string>
#include <memory>
#include "FiveByFiveBoard.h"
#include "FiveByFiveUI.h"
#include "WordBoard.h"
#include "WordUI.h"
#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalUI.h"
#include "MemoryBoard.h"
#include "MemoryConsoleUI.h"

using namespace std;
using namespace bgf;
void play_five_by_five()
{
    auto ui = make_shared<FiveByFiveUI>();
    auto board = make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void play_word() {
    auto ui = make_shared<WordUI>();
    auto board = make_shared<WordBoard>();
    auto players = ui->setup_players();
    GameEngine<char> engine(board, players, ui);
    engine.run();
}
void play_numerical()
{
	auto ui = make_shared<NumericalUI>();
	auto board = make_shared<NumericalBoard>();
	auto players = ui->setup_players();
	GameEngine<int> game(board, players, ui);
	game.run();
}

void play_memory()
{
	auto ui = make_shared<MemoryConsoleUI>();
	auto board = make_shared<MemoryBoard>();
	auto players =ui->setup_players();
	GameEngine<char> game(board, players, ui);
	game.run();
}

int main()
{
	string choice;
	while (true)
	{
        cout << "\n=================================\n";
        cout << "       Board Games Menu\n";
        cout << "=================================\n";
        cout << "1. Numerical Tic-Tac-Toe\n";
        cout << "2. Memory Tic-Tac-Toe\n";
        cout << "3. 5x5 Tic-Tac-Toe\n";
        cout << "4. Word Tic-Tac-Toe\n";
        cout << "0. Exit\n";
        cout << "Choose a game: ";
        cin >> choice;
        if (choice == "1") {
            play_numerical();
        }
        else if (choice == "2") {
            play_memory();
        }
        else if (choice == "3") {
            play_five_by_five();
        }
        else if (choice == "4") {
            play_word();
        }
        else if (choice == "0") {
            cout << "Goodbye!\n";
            break;
        }
        else {
            cout << "Invalid choice. Please try again.\n";
        }
    }
	return 0;
}