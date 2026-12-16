#include "FiveByFiveBoard.h"

FiveByFiveBoard::FiveByFiveBoard() : Board<char>(5, 5) {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            board[r][c] = ' ';
        }
    }
}

bool FiveByFiveBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

int FiveByFiveBoard::count_threes(char sym) const {
    int count = 0;

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] != sym) continue;

            if (in_bounds(r, c + 2) && board[r][c + 1] == sym && board[r][c + 2] == sym)
                count++;
            if (in_bounds(r + 2, c) && board[r + 1][c] == sym && board[r + 2][c] == sym)
                count++;
            if (in_bounds(r + 2, c + 2) && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym)
                count++;
            if (in_bounds(r + 2, c - 2) && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym)
                count++;
        }
    }

    return count;
}

bool FiveByFiveBoard::is_win(const Player<char>& player) const {
    if (n_moves < 24) return false;

    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';

    return count_threes(my_sym) > count_threes(opp_sym);
}

bool FiveByFiveBoard::is_lose(const Player<char>& player) const {
    if (n_moves < 24) return false;

    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';

    return count_threes(my_sym) < count_threes(opp_sym);
}

bool FiveByFiveBoard::is_draw(const Player<char>& player) const {
    if (n_moves < 24) return false;

    return count_threes('X') == count_threes('O');
}

std::vector<Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] == ' ') {
                moves.push_back(Move<char>(r, c, symbol));
            }
        }
    }

    return moves;
}