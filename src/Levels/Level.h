#ifndef LEVEL_H
#define LEVEL_H

#include <vector>
#include "../GameField.h"
#include "../Position.h"
#include "../Robot.h"
#include "../Factory.h"

class Level {
    private:
        GameField field_;
        Position player_position_;
        std::vector<Robot> robots_;
        std::vector<Position> robot_positions_;
        Factory factory_;
        
    public:
        Level(GameField field, Position player_position, std::vector<Robot> robots, std::vector<Position> robot_positions, Factory factory);

        Robot& add_robot(int x, int y);
        Robot& get_robot_by_ind(std::size_t i);
        Position& get_robot_position_by_ind(std::size_t i);
        std::vector<Robot>& get_changing_robots();
        std::vector<Position>& get_changing_robot_positions();
        Position& get_changing_player_position();
        GameField& get_changing_field();
        Factory& get_changing_factory();

        const GameField& get_field() const;
        const Position& get_player_position() const;
        const std::vector<Robot>& get_robots() const;
        const std::vector<Position>& get_robot_positions() const;
        const Factory& get_factory() const;
};

#endif