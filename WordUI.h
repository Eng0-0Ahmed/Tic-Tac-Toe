#ifndef WORD_UI_H
#define WORD_UI_H

#include "WordBoard.h"
#include <array>
#include <memory>
#include <optional>

using namespace std;
using namespace bgf;

class WordUI : public ConsoleUI<char> {
public:
    WordUI();
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

#endif
