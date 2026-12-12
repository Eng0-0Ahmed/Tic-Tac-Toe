#include "SUSBoard.h"


SUSBoard::SUSBoard(): bgf::Board<char>(3, 3, BLANK) {}

bool SUSBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (sym != 'S' && sym != 'U') {
        return false;

    }
    if (n_moves%2 == 0 && sym != 'S'){
        return false;
    }

    if (n_moves%2 != 0 && sym != 'U'){
        return false;
    }
    int before = count_all_sus();

    board[x][y] = sym;

    int after = count_all_sus();

    if (sym == 'S') {
        counter_player_1 += (after - before);
    }

    if (sym == 'U') {
        counter_player_2 += (after - before);
    }

    ++n_moves;
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    if (board[x][y] != sym){
        return false;
    }

    int before = count_all_sus();
    
    board[x][y] = BLANK;

    int after = count_all_sus();

        if (sym == 'S') {
        counter_player_1 -= (before - after);
    }

    if (sym == 'U') {
        counter_player_2 -= (before - after);
    }

    --n_moves;
    return true;
}

static bool count_all_sus_helper(char a, char b, char c){
    if(a == 'S' && b == 'U' && c == 'S'){
        return true;
    }
    return false;
}

int SUSBoard::count_all_sus() const{
    int counter_SUS = 0;
    for(int i=0; i<3;i++){
        if(count_all_sus_helper(board[i][0], board[i][1], board[i][2])){
            counter_SUS++;
        }
        if(count_all_sus_helper(board[0][i], board[1][i], board[2][i])){
            counter_SUS++;
        }
    }
    if (count_all_sus_helper(board[0][0], board[1][1], board[2][2])){
        counter_SUS++;
    }
        if (count_all_sus_helper(board[0][2], board[1][1], board[2][0])){
        counter_SUS++;
    }

    return counter_SUS;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const{
    char player_sym = player.get_symbol();
    if (n_moves!=9){
        return false;
    }

    if (player_sym == 'S' && counter_player_1 > counter_player_2){
        return true;
    }

    if (player_sym == 'U' && counter_player_2 > counter_player_1){
        return true;
    }
    return false;
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const{
    char player_sym = player.get_symbol();
    if (n_moves!=9){
        return false;
    }

    if (player_sym == 'S' && counter_player_1 < counter_player_2){
        return true;
    }

    if (player_sym == 'U' && counter_player_2 < counter_player_1){
        return true;
    }
    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const{
    if (n_moves!=9){
        return false;
    }

    if (counter_player_1 == counter_player_2){
        return true;
    }
    return false;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const{
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}