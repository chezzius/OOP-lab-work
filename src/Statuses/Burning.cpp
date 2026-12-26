#include <stdexcept>
#include "Burning.h"
#include "../Robot.h"

Burning::Burning(int turns):
    turns_left_(turns) {
        if(turns <= 0){
            throw std::invalid_argument("Burning turns must be positive");
        }
    }

std::string Burning::get_name() const{
    return "Burning";
}

bool Burning::blocks_ability(){
    return false;
}

bool Burning::blocks_movement(){
    return false;
}

int Burning::process_damage(int damage){
    return damage;
}

void Burning::process_turn(Robot& robot){
    if(turns_left_ > 0){
        robot.take_damage(damage_);
        turns_left_--;
    }
}

bool Burning::is_finished() const{
    return turns_left_ <= 0;
}

std::unique_ptr<IStatus> Burning::clone() const{
    return std::make_unique<Burning>(*this);
}

void Burning::merge(const IStatus& other){
    const Burning& burning = dynamic_cast<const Burning&>(other);
    turns_left_ += burning.turns_left_;
}

int Burning::get_state_value() const{
    return turns_left_;
}