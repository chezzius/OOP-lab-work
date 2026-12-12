#include "Teleportation.h"
#include "../GameField.h"
#include "../Position.h"

const std::string Teleportation::name_ = "Teleportation";

bool Teleportation::use(AbilityContext& context){
    const GameField& field = context.field;
    Position& user_position = context.user_position;
    int target_x = context.target_x;
    int target_y = context.target_y;
    int user_x = user_position.get_x();
    int user_y = user_position.get_y();

    if(target_x < user_x - radius_ || target_x > user_x + radius_){
        return false;
    }
    
    if(target_y < user_y - radius_ || target_y > user_y + radius_){
        return false;
    }

    if(!field.check_coordinates(target_x, target_y)){
        return false;
    }

    if(!field.check_passable(target_x, target_y)){
        return false;
    }

    for(std::size_t i = 0; i < context.robot_positions.size(); i++){
        if(context.robot_positions[i].get_x() == target_x && context.robot_positions[i].get_y() == target_y){
            return false;
        }
    }

    user_position.set_new_position(target_x, target_y);
    return true;
}

void Teleportation::upgrade(){
    if(energy_cost_ > upgrade_reducer_){
        energy_cost_ -= upgrade_reducer_;
    }
    ++upgrade_level_;
}

int Teleportation::get_energy_cost() const{
    return energy_cost_;
}

std::string Teleportation::get_name() const{
    return name_;
}

int Teleportation::get_range() const{
    return radius_;
}

std::unique_ptr<IAbility> Teleportation::clone() const{
    return std::make_unique<Teleportation>(*this);
}

int Teleportation::get_upgrade_level() const {
    return upgrade_level_;
}