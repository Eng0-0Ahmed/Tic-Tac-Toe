#include "BoardGame_Framework.h"
#include "NumericalBoard.h"

NumericalBoard:: NumericalBoard(): bgf::Board<int>(3, 3, 0) {}

bool NumericalBoard:: update_board(const bgf::Move<int>& move){
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != 0){
        return false;
    }
    else if (1> sym || sym >10){
        return false;
    }
    else if (used_numbers[sym]== true){
        return false;
    }
    else if (n_moves%2 == sym%2){
        return false;
    }
    else {
        board[x][y] = sym;
        used_numbers[sym]= true;
        ++n_moves;
        return true;
    }
}

bool NumericalBoard:: undo_move(const bgf::Move<int>& move){
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == 0|| sym < 1 || sym > 9){
        return false;
    }
    if (board[x][y] != sym) {
        return false;
    }
    else {
        board [x][y] = 0;
        used_numbers[sym] = false;
        --n_moves;
            return true;
    }
}

static bool win_helper(int x, int y, int z){
    if (x != 0 && y != 0 && z != 0 && x + y + z == 15){
        return true;
    }
    return false;
}

bool  NumericalBoard::is_win(const bgf::Player<int>& player) const{
    for (int i=0; i<3; i++){
        if (win_helper(board[i][0], board[i][1], board[i][2]) || win_helper(board[0][i], board[1][i], board[2][i])){
                return true;
            }
        }
    if (win_helper(board[0][0], board[1][1], board[2][2]) || win_helper(board[0][2], board[1][1], board[2][0])) {
        return true;
    }
    return false;
}
       

