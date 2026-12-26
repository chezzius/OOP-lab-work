#include <stdexcept>
#include <algorithm>
#include <string>
#include "Robot.h"

const int Robot::rankup_health_ = 10;
const int Robot::rankup_attack_ = 5;
const int Robot::up_xp_ = 15;
const int Robot::energy_to_attack_ = 25;
const int Robot::energy_to_heal_ = 10;
const int Robot::hp_to_get_healed_ = 10;

void Robot::check_negativity(int value, const std::string& name) const{
    if(value < 0){
        throw std::invalid_argument(name + " can't be negative");
    }
}

void Robot::check_positive(int value, const std::string& name) const{
    if(value <= 0){
        throw std::invalid_argument(name + " must be positive");
    }
}

Robot::Robot(int max_health, int max_energy, int attack, int speed, int exp_to_lvlup, int team, int initial_rank):
    health_(max_health),
    max_health_(max_health),
    energy_(max_energy),
    max_energy_(max_energy),
    cur_exp_(0),
    exp_to_lvlup_(exp_to_lvlup),
    attack_(attack),
    speed_(speed),
    rank_(1),
    team_(team),
    remain_pass_diff_(0),
    abilities_(),
    statuses_() {
        check_positive(max_health, "Max health");
        check_positive(max_energy, "Max energy");
        check_positive(exp_to_lvlup, "XP to level up");
        check_positive(speed, "Speed");
        check_negativity(attack, "Attack");
        if(team != 0 && team != 1){
            throw std::invalid_argument("Team must be either 0 or 1");
        }
        if(initial_rank < 1){
            throw std::invalid_argument("Initial rank must be positive");
        }
        while(rank_ < initial_rank){
            rank_up();
        }
}

Robot::Robot(const Robot& other):
    health_(other.health_),
    max_health_(other.max_health_),
    energy_(other.energy_),
    max_energy_(other.max_energy_),
    cur_exp_(other.cur_exp_),
    exp_to_lvlup_(other.exp_to_lvlup_),
    attack_(other.attack_),
    speed_(other.speed_),
    rank_(other.rank_),
    team_(other.team_),
    remain_pass_diff_(other.remain_pass_diff_),
    abilities_(),
    statuses_() {
        for(const auto& ability : other.abilities_){
            abilities_.push_back(ability->clone());
        }

        for(const auto& status : other.statuses_){
        statuses_.push_back(status->clone());
        }
}

Robot& Robot::operator=(const Robot& other){
    if(this == &other){
        return *this;
    }

    health_ = other.health_;
    max_health_ = other.max_health_;
    energy_ = other.energy_;
    max_energy_ = other.max_energy_;
    cur_exp_ = other.cur_exp_;
    exp_to_lvlup_ = other.exp_to_lvlup_;
    attack_ = other.attack_;
    speed_ = other.speed_;
    rank_ = other.rank_;
    team_ = other.team_;
    remain_pass_diff_ = other.remain_pass_diff_;
    abilities_.clear();
    statuses_.clear();

    for(const auto& ability : other.abilities_){
        abilities_.push_back(ability->clone());
    }

    for(const auto& status : other.statuses_){
        statuses_.push_back(status->clone());
    }

    return *this;
}    

void Robot::take_damage(int damage){
    check_negativity(damage, "Damage");

    for(auto& status : statuses_){
        damage = status->process_damage(damage);
    }

    health_ -= std::min(health_, damage);
}

void Robot::heal(int healing){
    check_negativity(healing, "Healing");

    health_ += std::min(healing, max_health_ - health_);
}

void Robot::restore_energy(int amount){
    check_negativity(amount, "Energy");

    energy_ += std::min(amount, max_energy_ - energy_);
}

bool Robot::spend_energy(int energy){
    check_negativity(energy, "Energy");

    if(energy > energy_){
        return false;
    }

    energy_ -= energy;
    return true;
}

void Robot::rank_up(){
    max_health_ += rankup_health_;
    health_ += rankup_health_;
    attack_ += rankup_attack_;
    speed_ += 1;
    exp_to_lvlup_ *= 2;
    rank_ += 1;
}

bool Robot::gain_exp(int exp){
    check_negativity(exp, "XP");
    bool ranked_up = false;

    cur_exp_ += exp;
    while(cur_exp_ >= exp_to_lvlup_){
        cur_exp_ -= exp_to_lvlup_;
        rank_up();
        ranked_up = true;
    }

    return ranked_up;
}


bool Robot::interact_with(Robot& other){
    if(team_ == other.team_){
        if(spend_energy(energy_to_heal_)){
            heal(hp_to_get_healed_);
        }

        return false;
    }
    else{
        if(spend_energy(energy_to_attack_)){
            other.take_damage(attack_);
            if(other.get_health() == 0){
                return gain_exp(up_xp_);
            }
        }
    }

    return false;
}

void Robot::set_remain_pass_diff(int difficulty){
    remain_pass_diff_ = difficulty;
}

void Robot::reduce_remain_pass_diff(){
    remain_pass_diff_ -= speed_;
    if(remain_pass_diff_ < 0){
        remain_pass_diff_ = 0;
    }
}

void Robot::add_ability(std::unique_ptr<IAbility> ability){
    abilities_.push_back(std::move(ability));
}

void Robot::use_ability(std::size_t index, AbilityContext& context){
    if(index >= abilities_.size()){
        return;
    }

    if(!can_use_ability()){
        return;
    }
 
    if(energy_ < abilities_[index]->get_energy_cost()){
        return;
    }

    if(abilities_[index]->use(context)){
        spend_energy(abilities_[index]->get_energy_cost());
    }
}

void Robot::upgrade_ability(std::size_t index){
    if(index >= abilities_.size()){
        return;
    }

    abilities_[index]->upgrade();
}

bool Robot::has_ability(const std::string& name) const{
    for(const auto& ability : abilities_){
        if(ability->get_name() == name){
            return true;
        }
    }

    return false;
}

const IAbility& Robot::get_ability(std::size_t index) const{
    return *abilities_[index];
}

bool Robot::has_status(const std::string& name) const{
    for(const auto& status : statuses_){
        if(status->get_name() == name){
            return true;
        }
    }

    return false;
}

void Robot::process_statuses(){
    for(auto& status : statuses_){
        status->process_turn(*this);
    }

    statuses_.erase(std::remove_if(statuses_.begin(), statuses_.end(), [](const std::unique_ptr<IStatus>& status){
        return status->is_finished();
    }), statuses_.end());
}

bool Robot::can_move(){
    for(auto& status : statuses_){
        if(status->blocks_movement()){
            return false;
        }
    }

    return true;
}

bool Robot::can_use_ability(){
    for(auto& status : statuses_){
        if(status->blocks_ability()){
            return false;
        }
    }

    return true;
}

void Robot::add_status(std::unique_ptr<IStatus> status){
    for(auto& cur_status : statuses_){
        if(cur_status->get_name() == status->get_name()){
            cur_status->merge(*status);
            return;
        }
    }
    
    statuses_.push_back(std::move(status));
}

void Robot::clear_statuses(){
    statuses_.clear();
}

int Robot::get_health() const {
    return health_;
}

int Robot::get_max_health() const {
    return max_health_;
}

int Robot::get_energy() const {
    return energy_;
}

int Robot::get_max_energy() const {
    return max_energy_;
}

int Robot::get_cur_exp() const {
    return cur_exp_;
}

int Robot::get_exp_to_lvlup() const {
    return exp_to_lvlup_;
}

int Robot::get_attack() const {
    return attack_;
}

int Robot::get_speed() const {
    return speed_;
}

int Robot::get_rank() const {
    return rank_;
}

int Robot::get_team() const {
    return team_;
}

int Robot::get_remain_pass_diff() const {
    return remain_pass_diff_;
}

std::size_t Robot::get_abilities_count() const{
    return abilities_.size();
}

std::size_t Robot::get_statuses_count() const{
    return statuses_.size();
}

const IStatus& Robot::get_status(std::size_t index) const{
    return *statuses_.at(index);
}