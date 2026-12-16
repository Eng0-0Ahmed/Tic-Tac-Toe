#include <iostream>
#include <string>
#include <memory>
#include "FourByFourBoard.h"
#include "FourByFourBoardUI.h"
#include "PyramidBoard.h"
#include "PyramidBoardUI.h"
#include "FiveByFiveBoard.h"
#include "FiveByFiveUI.h"
#include "WordBoard.h"
#include "WordUI.h"
#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalUI.h"
#include "MemoryBoard.h"
#include "MemoryConsoleUI.h"
#include "SUSBoard.h"
#include "SUSBoardUI.h"
#include "FourInRowBoard.h"
#include "FourInRowBoardUI.h"
#include "MisereBoard.h"
#include "MisereBoardUI.h"
#include "DiamondBoard.h"
#include "DiamondBoardUI.h"
#include "InfinityBoard.h"
#include "InfinityBoardUI.h"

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
void play_diamond()
{
	auto ui = make_shared<DiamondBoardUI>();
	auto board = make_shared<DiamondBoard>();
	auto players =ui->setup_players();
	GameEngine<char> game(board, players, ui);
	game.run();
}
void play_misere()
{
	auto ui = make_shared<MisereBoardUI>();
	auto board = make_shared<MisereBoard>();
	auto players =ui->setup_players();
	GameEngine<char> game(board, players, ui);
	game.run();
}
void play_four_by_four()
{
    auto ui = make_shared<FourByFourBoardUI>();
    auto board = make_shared<FourByFourBoard>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid()
{
    auto ui = make_shared<PyramidBoardUI>();
    auto board = make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    GameEngine<char> game(board, players, ui);
    game.run();
}
void play_infinity()
{
    auto ui = make_shared<InfinityBoardUI>();
    auto board = make_shared<InfinityBoard>();
    auto players = ui->setup_players();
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
        cout << "5. Diamond Tic-Tac-Toe\n";
        cout << "6. Misere Tic-Tac-Toe\n";
        cout << "7. 5x5 Tic-Tac-Toe\n";
        cout << "8. Word Tic-Tac-Toe\n";
        cout << "9. 4x4 Tic-Tac-Toe\n";
        cout << "10. Pyramid Tic-Tac-Toe\n";
        cout << "11. Infinity Tic-Tac-Toe\n";
        cout << "0. Exit\n";
        cout << "Choose a game: ";
        cin >> choice;
        if (choice == "1") {
            play_numerical();
        }
        else if (choice == "2") {
            play_memory();
        } 
        else if  (choice == "3"){
            play_sus();
        }
        else if (choice == "4"){
            play_four_in_row();
        }
        else if (choice == "5"){
            play_diamond();
        }
        else if (choice == "6"){
            play_misere();
        }
        else if (choice == "7") {
            play_five_by_five();
        }
        else if (choice == "8") {
            play_word();
        }
        else if (choice == "9") {
            play_four_by_four();
        }
        else if (choice == "10") {
            play_pyramid();
        }
        else if (choice == "11") {
            play_infinity();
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