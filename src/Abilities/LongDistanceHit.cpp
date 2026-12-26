#include "LongDistanceHit.h"
#include "../Robot.h"
#include "../Position.h"
#include "../Statuses/Burning.h"

const std::string LongDistanceHit::name_ = "Long Distance Hit";

bool LongDistanceHit::use(AbilityContext& context){
    Robot& target = context.robots[context.target_index];
    Position& target_position = context.robot_positions[context.target_index];
    
    int user_x = context.user_position.get_x();
    int user_y = context.user_position.get_y();

    if(target_position.get_x() >= user_x - radius_ && target_position.get_x() <= user_x + radius_ && target_position.get_y() >= user_y - radius_ && target_position.get_y() <= user_y + radius_){
        target.take_damage(damage_);
        target.add_status(std::make_unique<Burning>(3));
        return true;
    }

    return false;
}

void LongDistanceHit::upgrade(){
    damage_ *= upgrade_multiplier_;
    ++upgrade_level_;
}

int LongDistanceHit::get_energy_cost() const{
    return energy_cost_;
}

std::string LongDistanceHit::get_name() const{
    return name_;
}

int LongDistanceHit::get_range() const{
    return radius_;
}

std::unique_ptr<IAbility> LongDistanceHit::clone() const{
    return std::make_unique<LongDistanceHit>(*this);
}

int LongDistanceHit::get_upgrade_level() const {
    return upgrade_level_;
}