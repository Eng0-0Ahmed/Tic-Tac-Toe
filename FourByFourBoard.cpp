#include "FourByFourBoard.h"

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    board[0][0] = 'X';
    board[0][3] = 'X';
    board[1][1] = 'X';
    board[1][2] = 'X';

    board[2][1] = 'O';
    board[2][2] = 'O';
    board[3][0] = 'O';
    board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[from_x][from_y] != sym || board[to_x][to_y] != BLANK) return false;
    if (sym != 'X' && sym != 'O') return false;

    if ((n_moves % 2 == 0 && sym != 'X') ||
        (n_moves % 2 != 0 && sym != 'O')) return false;

    if (!((from_x == to_x && (from_y - to_y == 1 || to_y - from_y == 1)) ||
          (from_y == to_y && (from_x - to_x == 1 || to_x - from_x == 1))))
        return false;

    board[to_x][to_y] = sym;
    board[from_x][from_y] = BLANK;
    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int from_x = move.get_from_x().value();
    int from_y = move.get_from_y().value();
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[to_x][to_y] != sym || board[from_x][from_y] != BLANK) return false;

    board[from_x][from_y] = sym;
    board[to_x][to_y] = BLANK;
    --n_moves;
    return true;
}

bool FourByFourBoard::has_three(char sym) const {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (board[i][j] == sym && board[i][j+1] == sym &&
                board[i][j+2] == sym) return true;

            if (board[j][i] == sym && board[j+1][i] == sym &&
                board[j+2][i] == sym) return true;
        }
    }

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (board[i][j] == sym && board[i+1][j+1] == sym &&
                board[i+2][j+2] == sym) return true;

            if (board[i][j+2] == sym && board[i+1][j+1] == sym &&
                board[i+2][j] == sym) return true;
        }
    }

    return false;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool FourByFourBoard::is_draw(const bgf::Player<char>&) const {
    return get_valid_moves('X').empty() || get_valid_moves('O').empty();
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char sym) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (board[i][j] != sym) continue;

            if (i > 0 && board[i-1][j] == BLANK)
                moves.emplace_back(i-1, j, sym, i, j);
            if (i < 3 && board[i+1][j] == BLANK)
                moves.emplace_back(i+1, j, sym, i, j);
            if (j > 0 && board[i][j-1] == BLANK)
                moves.emplace_back(i, j-1, sym, i, j);
            if (j < 3 && board[i][j+1] == BLANK)
                moves.emplace_back(i, j+1, sym, i, j);
        }
    }

    return moves;
}
