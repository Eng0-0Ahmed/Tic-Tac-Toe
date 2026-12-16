#ifndef WORD_BOARD_H
#define WORD_BOARD_H

#include "BoardGame_Framework.h"
#include <set>
#include <string>
#include <vector>

using namespace std;
using namespace bgf;

class WordBoard : public Board<char> {
private:
    set<string> dict;
    bool is_valid_word(char a, char b, char c) const;

public:
    WordBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

#endif