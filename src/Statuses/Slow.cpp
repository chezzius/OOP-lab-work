#include "Slow.h"

Slow::Slow(int turns):
    turns_left_(turns) {

    }

std::string Slow::get_name() const{
    return "Slow";
}

bool Slow::blocks_movement(){
    if(turns_left_ > 0){
        turns_left_--;
        return true;
    }

    return false;
}

bool Slow::blocks_ability(){
    return false;
}

int Slow::process_damage(int damage){
    return damage;
}

void Slow::process_turn(Robot&){
    return;
}

bool Slow::is_finished() const{
    return turns_left_ <= 0;
}

std::unique_ptr<IStatus> Slow::clone() const{
    return std::make_unique<Slow>(*this);
}

void Slow::merge(const IStatus& other){
    const Slow& slow = dynamic_cast<const Slow&>(other);
    turns_left_ += slow.turns_left_;
}

int Slow::get_state_value() const{
    return turns_left_;
}