#include "PyramidBoard.h"

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {
    board[0][0] = '#';
    board[0][1] = '#';
    board[0][3] = '#';
    board[0][4] = '#';
    board[1][0] = '#';
    board[1][4] = '#';
}

bool PyramidBoard::is_playable(int row, int column) const {
    if (!in_bounds(row, column)) return false;
    if (row == 0) return column == 2;
    if (row == 1) return column >= 1 && column <= 3;
    if (row == 2) return true;
    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int column = move.get_y();
    char symbol = move.get_symbol();

    if (!is_playable(row, column)) return false;
    if (board[row][column] != BLANK) return false;
    if (symbol != 'X' && symbol != 'O') return false;

    board[row][column] = symbol;
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int row = move.get_x();
    int column = move.get_y();

    if (!is_playable(row, column)) return false;
    if (board[row][column] != move.get_symbol()) return false;

    board[row][column] = BLANK;
    if (n_moves > 0) --n_moves;
    return true;
}

bool PyramidBoard::has_three(char symbol) const {
    const int lines[7][3][2] = {
        {{1,1}, {1,2}, {1,3}},
        {{2,0}, {2,1}, {2,2}},
        {{2,1}, {2,2}, {2,3}},
        {{2,2}, {2,3}, {2,4}},
        {{0,2}, {1,2}, {2,2}},
        {{0,2}, {1,1}, {2,0}},
        {{0,2}, {1,3}, {2,4}}
    };

    for (const auto& line : lines) {
        if (board[line[0][0]][line[0][1]] == symbol &&
            board[line[1][0]][line[1][1]] == symbol &&
            board[line[2][0]][line[2][1]] == symbol)
            return true;
    }
    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9;
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 5; ++column) {
            if (is_playable(row, column) && board[row][column] == BLANK)
                moves.emplace_back(row, column, symbol);
        }
    }
    return moves;
}
