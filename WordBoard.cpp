#include "WordBoard.h"
#include <fstream>
#include <cctype>

WordBoard::WordBoard() : Board<char>(3, 3) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' ';
        }
    }

    ifstream file("dic.txt");
    string word;
    while (file >> word) {
        for (int i = 0; i < word.size(); i++) {
            word[i] = toupper(word[i]);
        }
        dict.insert(word);
    }
}

bool WordBoard::is_valid_word(char a, char b, char c) const {
    if (a == ' ' || b == ' ' || c == ' ')
        return false;

    string w = "";
    w += a;
    w += b;
    w += c;

    string rev = "";
    rev += c;
    rev += b;
    rev += a;

    return dict.count(w) > 0 || dict.count(rev) > 0;
}

bool WordBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char ch = toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != ' ')
        return false;

    if (ch < 'A' || ch > 'Z')
        return false;

    board[x][y] = ch;
    n_moves++;
    return true;
}

bool WordBoard::is_win(const Player<char>& player) const {
    for (int i = 0; i < 3; i++) {
        if (is_valid_word(board[i][0], board[i][1], board[i][2]))
            return true;
    }

    for (int j = 0; j < 3; j++) {
        if (is_valid_word(board[0][j], board[1][j], board[2][j]))
            return true;
    }

    if (is_valid_word(board[0][0], board[1][1], board[2][2]))
        return true;

    if (is_valid_word(board[0][2], board[1][1], board[2][0]))
        return true;

    return false;
}

bool WordBoard::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

vector<Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                for (char c = 'A'; c <= 'Z'; c++) {
                    moves.push_back(Move<char>(i, j, c));
                }
            }
        }
    }

    return moves;
}