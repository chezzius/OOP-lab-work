#include <stdexcept>
#include <cstdlib>
#include <algorithm>
#include "RandomLevelGenerator.h"

Level RandomLevelGenerator::generate(int level_number){
    if(level_number < 1){
        throw std::invalid_argument("Level number must be positive");
    }

    int height = 8 + std::rand() % 8;
    int width = 8 + std::rand() % 8;

    int status_chance = std::min(25 + (level_number - 1) * 5, 80);
    int second_status_chance = std::min(5 + (level_number - 1) * 2, 40);

    GameField field(height, width, status_chance, second_status_chance);

    int factory_x = std::rand() % (width - 1);
    int factory_y = std::rand() % (height - 1);

    Factory factory(factory_x, factory_y, factory_spawn_interval_, level_number);

    std::vector<Position> free_positions = get_free_positions(field, factory);

    if(free_positions.empty()){
        throw std::invalid_argument("No free positions");
    }

    std::size_t i = std::rand() % free_positions.size();

    Position player_position = free_positions[i];
    free_positions.erase(free_positions.begin() + i);

    std::vector<Robot> robots;
    std::vector<Position> robot_positions;

    int robots_amount = std::min(2 + std::rand() % (level_number + 1), max_amount_of_robots_);
    for(int i = 0; i < robots_amount && !free_positions.empty(); i++){
        Robot robot = factory.create_robot();
        std::size_t pos_ind = std::rand() % free_positions.size();
        Position robot_position = free_positions[pos_ind];
        free_positions.erase(free_positions.begin() + pos_ind);
        robots.push_back(robot);
        robot_positions.push_back(robot_position);
    }

    Level level(field, player_position, robots, robot_positions, factory);

    return level;
}

std::vector<Position> RandomLevelGenerator::get_free_positions(const GameField& field, const Factory& factory){
    std::vector<Position> free_positions;
    for(int x = 0; x < field.get_width(); x++){
        for(int y = 0; y < field.get_height(); y++){
            if(field.check_passable(x, y) && !factory.occupies(x, y)){
                free_positions.push_back(Position(x, y));
            }
        }
    }

    return free_positions;
}