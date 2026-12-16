#ifndef FIVE_BY_FIVE_UI_H
#define FIVE_BY_FIVE_UI_H

#include "FiveByFiveBoard.h"
#include <array>
#include <memory>
#include <optional>

using namespace std;
using namespace bgf;

class FiveByFiveUI : public ConsoleUI<char> {
public:
    FiveByFiveUI();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

#endif
