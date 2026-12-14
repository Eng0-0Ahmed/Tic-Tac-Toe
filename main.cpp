#include <iostream>
#include <string>
#include <memory>
#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalUI.h"
#include "MemoryBoard.h"
#include "MemoryConsoleUI.h"
#include "SUSBoard.h"
#include "SUSBoardUI.h"
#include "FourInRowBoard.h"
#include "FourInRowBoardUI.h"


using namespace std;
using namespace bgf;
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

void play_sus()
{
	auto ui = make_shared<SUSBoardUI>();
	auto board = make_shared<SUSBoard>();
	auto players =ui->setup_players();
	GameEngine<char> game(board, players, ui);
	game.run();
}

void play_four_in_row()
{
	auto ui = make_shared<FourInRowBoardUI>();
	auto board = make_shared<FourInRowBoard>();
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
        cout << "3. SUS Tic-Tac-Toe\n";
        cout << "4. FourInRow Tic-Tac-Toe\n";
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
            play_sus();
        }
        else if (choice == "4"){
            play_four_in_row();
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