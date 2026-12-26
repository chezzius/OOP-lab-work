#include <vector>
#include "HitAround.h"
#include "../Position.h"
#include "../Robot.h"
#include "../Statuses/Overload.h"

const std::string HitAround::name_ = "Hit Around";

bool HitAround::use(AbilityContext& context){
    Position& user_position = context.user_position;
    std::vector<Robot>& robots = context.robots;
    std::vector<Position>& robot_positions = context.robot_positions;
    
    int user_x = user_position.get_x();
    int user_y = user_position.get_y();

    bool has_hit = false;
    for(std::size_t i = 0; i < robots.size(); i++){
        if(robot_positions[i].get_x() >= user_x - radius_ && robot_positions[i].get_x() <= user_x + radius_){
            if(robot_positions[i].get_y() >= user_y - radius_ && robot_positions[i].get_y() <= user_y + radius_){
                robots[i].take_damage(damage_);
                robots[i].add_status(std::make_unique<Overload>());
                has_hit = true;
            }
        }
    }

    return has_hit;
}

void HitAround::upgrade(){
    radius_ += upgrade_addition_;
    ++upgrade_level_;
}

int HitAround::get_energy_cost() const{
    return energy_cost_;
}

std::string HitAround::get_name() const{
    return name_;
}

int HitAround::get_range() const{
    return radius_;
}

std::unique_ptr<IAbility> HitAround::clone() const{
    return std::make_unique<HitAround>(*this);
}

int HitAround::get_upgrade_level() const {
    return upgrade_level_;
}