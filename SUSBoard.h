#pragma once

#include "BoardGame_Framework.h"
#include <vector>

class SUSBoard: public bgf::Board <char>{
private:
    static constexpr char BLANK = ' ';
    int counter_player_1 = 0;
    int counter_player_2 = 0;
    int count_sus_through(int x, int y) const;
public:
    SUSBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};