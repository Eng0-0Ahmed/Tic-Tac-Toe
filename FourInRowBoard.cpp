#include "FourInRowBoard.h"

FourInRowBoard::FourInRowBoard(): bgf::Board<char>(6, 7, BLANK) {}

bool FourInRowBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (x != rows - 1 && board[x + 1][y] == BLANK){
        return false;
    }
    if (sym != 'X' && sym != 'O') {
        return false;

    }
    if (n_moves%2 == 0 && sym != 'X'){
        return false;
    }

    if (n_moves%2 != 0 && sym != 'O'){
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FourInRowBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    if (board[x][y] != sym){
        return false;
    }

    if (x != 0 && board[x - 1][y] != BLANK) {
        return false;
    }
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

static bool win_helper(char a, char b, char c, char d, char sym){
    if (a == sym &&  b == sym && c == sym && d == sym){
        return true;
    }
    return false;
}

bool FourInRowBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns - 3; ++j) {
            if (win_helper(board[i][j], board[i][j+1], board[i][j+2], board[i][j+3], sym)) {
                return true;
            }
        }
    }

    for (int i = 0; i < rows-3; i++){
        for (int j = 0; j < columns; ++j){
            if (win_helper(board[i][j], board[i+1][j], board[i+2][j], board[i+3][j], sym)) {
                return true;
            }
        }
    }

    for (int i = 0; i < rows-3; i++){
        for (int j = 0; j < columns-3; ++j){
            if (win_helper(board[i][j], board[i+1][j+1], board[i+2][j+2], board[i+3][j+3], sym)) {
                return true;
            }
        }
    }

    for (int i = 0; i < rows-3; i++){
        for (int j = 3; j < columns; ++j){
            if (win_helper(board[i][j], board[i+1][j-1], board[i+2][j-2], board[i+3][j-3], sym)) {
                return true;
            }
        }
    }
    return false;
}

bool FourInRowBoard::is_lose(const bgf::Player<char>& player) const{
    if (is_win(player)){
        return true;
    }
    return false;
}
bool FourInRowBoard::is_draw(const bgf::Player<char>& player) const{
    if (!is_win(player) && n_moves == 42){
        return true;
    }
    return false;
}

std::unique_ptr<bgf::Board<char>> FourInRowBoard::clone() const{
    return std::make_unique<FourInRowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInRowBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(columns);
    for (int j = 0; j < columns ; ++j) {
        for (int i = rows - 1; i >= 0; --i) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
                break;
            }
        }
    }
    return moves;
}
