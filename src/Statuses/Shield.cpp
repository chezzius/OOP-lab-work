#include "Shield.h"

Shield::Shield(int shield):
    defenced_(shield){
    }

std::string Shield::get_name() const{
    return "Shield";
}

bool Shield::blocks_movement(){
    return false;
}

bool Shield::blocks_ability(){
    return false;
}

void Shield::process_turn(Robot&){
    return;
}

int Shield::process_damage(int damage){
    if(defenced_ >= damage){
        defenced_ -= damage;
        return 0;
    }

    int remaining_damage = damage - defenced_;
    defenced_ = 0;

    return remaining_damage;
}

bool Shield::is_finished() const{
    return defenced_ <= 0;
}

std::unique_ptr<IStatus> Shield::clone() const{
    return std::make_unique<Shield>(*this);
}

void Shield::merge(const IStatus& other){
    const Shield& shield = dynamic_cast<const Shield&>(other);
    defenced_ += shield.defenced_;
}

int Shield::get_state_value() const{
    return defenced_;
}