#include "Overload.h"

std::string Overload::get_name() const{
    return "Overload";
}

bool Overload::blocks_movement(){
    return false;
}

bool Overload::blocks_ability(){
    if(active_){
        active_ = false;
        return true;
    }

    return false;
}

int Overload::process_damage(int damage){
    return damage;
}

void Overload::process_turn(Robot&){
    return;
}

bool Overload::is_finished() const{
    return !active_;
}

std::unique_ptr<IStatus> Overload::clone() const{
    return std::make_unique<Overload>(*this);
}

void Overload::merge(const IStatus& other){
    const Overload& overload = dynamic_cast<const Overload&>(other);
    active_ = active_ || overload.active_;
}

int Overload::get_state_value() const{
    return active_ ? 1 : 0;
}