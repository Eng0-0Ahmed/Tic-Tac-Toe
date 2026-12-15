#include "DiamondBoard.h"
#include <cstdlib>
using namespace std;

// The diamond lives inside a 7x7 grid. A cell is playable only if it is
// within distance 3 of the center (3,3). This gives 25 playable cells.
static bool inside_diamond(int r, int c) {
    return abs(r - 3) + abs(c - 3) <= 3;
}

// ' ' = outside the diamond, '.' = empty playable cell
DiamondBoard::DiamondBoard() : bgf::Board<char>(7, 7, ' ') {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (inside_diamond(i, j)) {
                board[i][j] = '.';
            }
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }
    if (board[x][y] != '.') {
        return false;
    }
    if (sym != 'X' && sym != 'O') {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = '.';
    n_moves--;
    return true;
}

// Is there a straight run of 'length' cells, all equal to sym,
// going in direction (dr, dc) from any starting cell?
bool DiamondBoard::has_run(char sym, int length, int dr, int dc) const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            bool ok = true;
            for (int k = 0; k < length; k++) {
                int r = i + k * dr;
                int c = j + k * dc;
                if (!in_bounds(r, c) || board[r][c] != sym) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                return true;
            }
        }
    }
    return false;
}

// Win = a line of 3 AND a line of 4 in two DIFFERENT directions.
// Two lines in different directions can share at most one cell,
// so the "share one common mark" rule is automatic.
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    int dr[4] = { 0, 1, 1, 1 };
    int dc[4] = { 1, 0, 1, -1 };

    for (int d1 = 0; d1 < 4; d1++) {
        if (!has_run(s, 3, dr[d1], dc[d1])) {
            continue;
        }
        for (int d2 = 0; d2 < 4; d2++) {
            if (d2 != d1 && has_run(s, 4, dr[d2], dc[d2])) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves == 25 && !is_win(player)) {
        return true;
    }
    return false;
}

vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == '.') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return make_unique<DiamondBoard>(*this);
}
