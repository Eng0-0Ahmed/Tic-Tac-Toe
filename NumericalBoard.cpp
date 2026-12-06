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