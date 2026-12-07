#include "MemoryBoard.h"
using namespace std;

MemoryBoard::MemoryBoard() : bgf::Board<char>(3, 3, ' ') {}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }
    if (board[x][y] != ' ') {
        return false;
    }
    if (sym != 'X' && sym != 'O') {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

static bool same_three(char a, char b, char c, char sym) {
    if (a == sym && b == sym && c == sym) {
        return true;
    }
    return false;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {
        if (same_three(board[i][0], board[i][1], board[i][2], s)) {
            return true;
        }
        if (same_three(board[0][i], board[1][i], board[2][i], s)) {
            return true;
        }
    }
    if (same_three(board[0][0], board[1][1], board[2][2], s)) {
        return true;
    }
    if (same_three(board[0][2], board[1][1], board[2][0], s)) {
        return true;
    }
    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves == 9 && !is_win(player)) {
        return true;
    }
    return false;
}

vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return make_unique<MemoryBoard>(*this);
}

vector<vector<char>> MemoryBoard::get_display_matrix() const {
    vector<vector<char>> shown = board;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (shown[i][j] != ' ') {
                shown[i][j] = '?';
            }
        }
    }
    return shown;
}
