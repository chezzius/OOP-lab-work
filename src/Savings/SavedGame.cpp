#include "SavedGame.h"

SavedGame::SavedGame(GameMode mode, int current_level, Robot player, Level level, std::vector<Level> remaining_levels):
    mode_(mode),
    current_level_(current_level),
    player_(std::move(player)),
    level_(std::move(level)),
    remaining_levels_(std::move(remaining_levels)){
        
    }

GameMode SavedGame::get_mode() const{
    return mode_;
}

int SavedGame::get_current_level() const{
    return current_level_;
}

const Robot& SavedGame::get_player() const{
    return player_;
}

const Level& SavedGame::get_level() const{
    return level_;
}

const std::vector<Level>& SavedGame::get_remaining_levels() const{
    return remaining_levels_;
}