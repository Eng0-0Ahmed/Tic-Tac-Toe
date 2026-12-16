#include "InfinityBoard.h"

InfinityBoard::InfinityBoard() : Board<char>(3, 3) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' ';
        }
    }
}

bool InfinityBoard::has_three(char symbol) const {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != symbol)
                continue;

            if (in_bounds(i, j + 2) &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol)
                return true;

            if (in_bounds(i + 2, j) &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol)
                return true;

            if (in_bounds(i + 2, j + 2) &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol)
                return true;

            if (in_bounds(i + 2, j - 2) &&
                board[i + 1][j - 1] == symbol &&
                board[i + 2][j - 2] == symbol)
                return true;
        }
    }

    return false;
}

bool InfinityBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ')
        return false;

    board[x][y] = symbol;
    move_history.push({ x, y });
    n_moves++;

    if (n_moves % 3 == 0 && !has_three(symbol)) {
        pair<int, int> oldest = move_history.front();
        move_history.pop();
        board[oldest.first][oldest.second] = ' ';
    }

    return true;
}

bool InfinityBoard::is_win(const Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool InfinityBoard::is_draw(const Player<char>& player) const {
    return move_history.size() == 9 && !is_win(player);
}

vector<Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}