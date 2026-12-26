#include "Healing.h"
#include "../Robot.h"
#include "../Statuses/Shield.h"

const std::string Healing::name_ = "Healing";

bool Healing::use(AbilityContext& context){
    Robot& user = context.user;

    int missing_heal = user.get_max_health() - user.get_health();
    int overheal = amount_of_heal_ - missing_heal;
    if(overheal < 0){
        overheal = 0;
    }
    
    user.heal(amount_of_heal_);
    if(overheal > 0){
        user.add_status(std::make_unique<Shield>(overheal));
    }
    return true;
}

void Healing::upgrade(){
    amount_of_heal_ *= upgrade_multiplier_;
    ++upgrade_level_;
}

int Healing::get_energy_cost() const{
    return energy_cost_;
}

std::string Healing::get_name() const{
    return name_;
}

int Healing::get_range() const{
    return 0;
}

std::unique_ptr<IAbility> Healing::clone() const{
    return std::make_unique<Healing>(*this);
}

int Healing::get_upgrade_level() const {
    return upgrade_level_;
}