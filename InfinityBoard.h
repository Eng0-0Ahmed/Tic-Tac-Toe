#ifndef INFINITY_BOARD_H
#define INFINITY_BOARD_H

#include "BoardGame_Framework.h"
#include <queue>
#include <utility>
#include <vector>

using namespace std;
using namespace bgf;

class InfinityBoard : public Board<char> {
private:
    queue<pair<int, int>> move_history;
    bool has_three(char symbol) const;

public:
    InfinityBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

#endif