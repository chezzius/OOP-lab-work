#ifndef SAVED_GAME_H
#define SAVED_GAME_H

#include <utility>
#include <vector>
#include "GameMode.h"
#include "../Robot.h"
#include "../Levels/Level.h"

class SavedGame{
    private:
        GameMode mode_;
        int current_level_;
        Robot player_;
        Level level_;
        std::vector<Level> remaining_levels_;

    public:
        SavedGame(GameMode mode, int current_level, Robot player, Level level, std::vector<Level> remaining_levels);
        GameMode get_mode() const;
        int get_current_level() const;
        const Robot& get_player() const;
        const Level& get_level() const;
        const std::vector<Level>& get_remaining_levels() const;
};

#endif