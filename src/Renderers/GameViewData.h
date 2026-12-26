#ifndef GAME_VIEW_DATA_H
#define GAME_VIEW_DATA_H

#include <string>
#include <vector>
#include "../Robot.h"
#include "../GameField.h"
#include "../Position.h"
#include "../Factory.h"

class GameViewData{
    public:
        const GameField& field;
        const Robot& player;
        const Position& player_position;
        const std::vector<Robot>& robots;
        const std::vector<Position>& robot_positions;
        const std::string& last_message;
        const Factory& factory;
};

#endif