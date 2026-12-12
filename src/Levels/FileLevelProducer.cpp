#include <fstream>
#include <stdexcept>
#include <utility>
#include "FileLevelProducer.h"

FileLevelProducer::FileLevelProducer(const std::string& filename){
    std::ifstream file(filename);

    if(!file.is_open()){
        throw std::invalid_argument("Cannot open levels file");
    }

    std::string keyword;
    while(file >> keyword){
        if(keyword != "LEVEL"){
            throw std::invalid_argument("Expected LEVEL");
        }

        levels_.push_back(read_level(file));
    }

    if(levels_.empty()){
        throw std::invalid_argument("No levels found");
    }
}

Level FileLevelProducer::read_level(std::istream& input){
    std::string keyword;
    int height, width;
    int status_chance, second_status_chance;

    if(!(input >> keyword >> height >> width) || keyword != "SIZE"){
        throw std::invalid_argument("Invalid SIZE");
    }

    if(!(input >> keyword >> status_chance >> second_status_chance) || keyword != "STATUS_CHANCES"){
        throw std::invalid_argument("Invalid STATUS_CHANCES");
    }

    GameField field(height, width, status_chance, second_status_chance);

    int player_x, player_y;

    if(!(input >> keyword >> player_x >> player_y) || keyword != "PLAYER"){
        throw std::invalid_argument("Invalid PLAYER");
    }

    Position player_position(player_x, player_y);

    int factory_x, factory_y, spawn_interval, robot_rank;

    if(!(input >> keyword >> factory_x >> factory_y >> spawn_interval >> robot_rank) || keyword != "FACTORY"){
        throw std::invalid_argument("Invalid FACTORY");
    }

    Factory factory(factory_x, factory_y, spawn_interval, robot_rank);

    std::vector<Robot> robots;
    std::vector<Position> robot_positions;
    int robots_amount;
    if(!(input >> keyword >> robots_amount) || keyword != "ROBOTS"){
        throw std::invalid_argument("Invalid ROBOTS");
    }
    if(robots_amount < 0){
        throw std::invalid_argument("Amount of robots can't be negative");
    }
    for(int i = 0; i < robots_amount; i++){
        int robot_x, robot_y;

        if(!(input >> keyword >> robot_x >> robot_y) || keyword != "ROBOT"){
            throw std::invalid_argument("Invalid ROBOT");
        }

        Robot robot = factory.create_robot();
        Position robot_position(robot_x, robot_y);
        robots.push_back(robot);
        robot_positions.push_back(robot_position);
    }

    int walls_amount;
    if(!(input >> keyword >> walls_amount) || keyword != "WALLS"){
        throw std::invalid_argument("Invalid WALLS");
    }
    if(walls_amount < 0){
        throw std::invalid_argument("Amount of walls can't be negative");
    }
    for(int i = 0; i < walls_amount; i ++){
        int wall_x, wall_y;

        if(!(input >> keyword >> wall_x >> wall_y) || keyword != "WALL"){
            throw std::invalid_argument("Invalid WALL");
        }

        field.change_passing(wall_x, wall_y, false);
    }

    int diffi_amount; 
    if(!(input >> keyword >> diffi_amount) || keyword != "DIFFICULTIES"){
        throw std::invalid_argument("Invalid DIFFICULTIES");
    }
    if(diffi_amount < 0){
        throw std::invalid_argument("Amount of difficulties can't be negative");
    }
    for(int i = 0; i < diffi_amount; i++){
        int diff_x, diff_y, diff;

        if(!(input >> keyword >> diff_x >> diff_y >> diff) || keyword != "DIFFICULTY"){
            throw std::invalid_argument("Invalid DIFFICULTY");
        }

        field.change_difficulty_of_passing(diff_x, diff_y, diff);
    }

    if(!(input >> keyword) || keyword != "END"){
        throw std::invalid_argument("Expected END");
    }

    return Level(field, player_position, robots, robot_positions, factory);
}

bool FileLevelProducer::has_next_level() const{
    return current_level_ < levels_.size();
}

Level FileLevelProducer::next_level(){
    if(!has_next_level()){
        throw std::out_of_range("No more levels");
    }

    Level level = levels_[current_level_];
    current_level_++;

    return level;
}

std::size_t FileLevelProducer::get_current_level() const{
    return current_level_;
}

std::vector<Level> FileLevelProducer::get_remaining_levels() const{
    return std::vector<Level>(levels_.begin() + current_level_, levels_.end());
}

FileLevelProducer::FileLevelProducer(std::vector<Level> remaining_levels):
    levels_(std::move(remaining_levels)){}