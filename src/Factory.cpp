#include <stdexcept>
#include <memory>
#include <cstdlib>
#include <algorithm>
#include "Factory.h"
#include "Abilities/Healing.h"
#include "Abilities/Teleportation.h"

Factory::Factory(int x, int y, int spawn_interval, int robot_rank):
    x_(x),
    y_(y),
    spawn_interval_(spawn_interval),
    turns_passed_(0),
    robot_rank_(std::min(robot_rank, max_robot_rank)) {
        if(spawn_interval <= 0){
            throw std::invalid_argument("Spawn interval must be positive");
        }
        if(robot_rank < 1){
            throw std::invalid_argument("Factory robot rank must be positive");
        }
    }

void Factory::give_enemy_ability(Robot& robot) const{
    if(std::rand() % 2 == 0){
        robot.add_ability(std::make_unique<Healing>());
    }
    else{
        robot.add_ability(std::make_unique<Teleportation>());
    }
}

bool Factory::next_turn(){
    turns_passed_++;
    if(turns_passed_ >= spawn_interval_){
        turns_passed_ = 0;
        return true;
    }
    return false;
}

bool Factory::occupies(int x, int y) const{
    if(x <= x_ + 1 && x >= x_ && y <= y_ + 1 && y >= y_){
        return true;
    }
    return false;
}

Robot Factory::create_robot() const{
    Robot robot(50, 100, 10, 1, 30, 1, robot_rank_);
    give_enemy_ability(robot);
    return robot;
}

int Factory::get_x() const{
    return x_;
}

int Factory::get_y() const{
    return y_;
}