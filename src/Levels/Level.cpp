#include <stdexcept>
#include "Level.h"

Level::Level(GameField field, Position player_position, std::vector<Robot> robots, std::vector<Position> robot_positions, Factory factory):
    field_(field),
    player_position_(player_position),
    robots_(robots),
    robot_positions_(robot_positions),
    factory_(factory) {
        if(robots_.size() != robot_positions_.size()){
            throw std::invalid_argument("Amount of robots and their positions are not the same!");
        }

        int player_x = player_position_.get_x();
        int player_y = player_position_.get_y();
        if(not field_.check_coordinates(player_x, player_y)){
            throw std::invalid_argument("Player coordinates are incorrect");
        }
        
        if(not field_.check_passable(player_x, player_y)){
            throw std::invalid_argument("Player position is not passable");
        }

        for(std::size_t i = 0; i < robot_positions_.size(); i++){
            if(not field_.check_coordinates(robot_positions_[i].get_x(), robot_positions_[i].get_y())){
                throw std::invalid_argument("Robot position is incorrect");
            }
            if(not field_.check_passable(robot_positions_[i].get_x(), robot_positions_[i].get_y())){
                throw std::invalid_argument("Robot position is not passable");
            }
        }

        for(std::size_t i = 0; i < robot_positions_.size(); ++i){
            if(robots_[i].get_health() == 0){
                continue;
            }

            int x = robot_positions_[i].get_x();
            int y = robot_positions_[i].get_y();
            if(player_x == x && player_y == y){
                throw std::invalid_argument("Robots can't be placed in the same position");
            }

            for(std::size_t j = i + 1; j < robot_positions_.size(); ++j){
                if(robots_[j].get_health() != 0 && robot_positions_[j].get_x() == x && robot_positions_[j].get_y() == y){
                    throw std::invalid_argument("Robots can't be placed in the same position");
                }
            }
        }

        int fx = factory_.get_x();
        int fy = factory_.get_y();
        for(int y = fy; y <= fy + 1; y++){
            for(int x = fx; x <= fx + 1; x++){
                if(not field_.check_coordinates(x, y)){
                    throw std::invalid_argument("The factory can't be placed there");
                }
                if(not field_.check_passable(x, y)){
                    throw std::invalid_argument("The factory must be placed on passable cells");
                }
                if(player_x == x && player_y == y){
                    throw std::invalid_argument("The factory can't be placed on the same spot with Player");
                }
                for(std::size_t i = 0; i < robots_.size(); i++){
                    if(robot_positions_[i].get_x() == x && robot_positions_[i].get_y() == y){
                        throw std::invalid_argument("The factory can't be placed on the same spot with robots");
                    }
                }
            }
        }
    }

Robot& Level::add_robot(int x, int y){
    robots_.push_back(factory_.create_robot());
    robot_positions_.push_back(Position(x, y));
    return robots_.back();
}

Robot& Level::get_robot_by_ind(std::size_t i){
    return robots_[i];
}

Position& Level::get_robot_position_by_ind(std::size_t i){
    return robot_positions_[i];
}

std::vector<Robot>& Level::get_changing_robots(){
    return robots_;
}

std::vector<Position>& Level::get_changing_robot_positions(){
    return robot_positions_;
}

Position& Level::get_changing_player_position(){
    return player_position_;
}

GameField& Level::get_changing_field(){
    return field_;
}

Factory& Level::get_changing_factory(){
    return factory_;
}

const GameField& Level::get_field() const{
    return field_;
}

const Position& Level::get_player_position() const{
    return player_position_;
}
const std::vector<Robot>& Level::get_robots() const{
    return robots_;
}

const std::vector<Position>& Level::get_robot_positions() const{
    return robot_positions_;
}

const Factory& Level::get_factory() const{
    return factory_;
}