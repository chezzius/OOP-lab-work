#ifndef ABILITY_CONTEXT_H
#define ABILITY_CONTEXT_H

#include <vector>

class Robot;
class GameField;
class Position;

class AbilityContext{
    public:
        int target_x;
        int target_y;
        int target_index;
        const GameField& field;
        Robot& user;
        Position& user_position;
        std::vector<Robot>& robots;
        std::vector<Position>& robot_positions;

};

#endif