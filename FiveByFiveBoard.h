#ifndef FIVE_BY_FIVE_BOARD_H
#define FIVE_BY_FIVE_BOARD_H

#include "BoardGame_Framework.h"
#include <vector>

using namespace bgf;

class FiveByFiveBoard : public Board<char> {
private:
    int count_threes(char sym) const;

public:
    FiveByFiveBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

#endif
