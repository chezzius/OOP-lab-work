#ifndef ROBOT_H
#define ROBOT_H

#include <string>
#include <vector>
#include <memory>
#include "Abilities/IAbility.h"
#include "Statuses/IStatus.h"

class Robot{
    friend class SaveManager;
    
    private:
        int health_;
        int max_health_;
        int energy_;
        int max_energy_;
        int cur_exp_;
        int exp_to_lvlup_;
        int attack_;
        int speed_;
        int rank_;
        int team_;
        int remain_pass_diff_;
        std::vector<std::unique_ptr<IAbility>> abilities_;
        std::vector<std::unique_ptr<IStatus>> statuses_;
        static const int rankup_health_;
        static const int rankup_attack_;
        static const int up_xp_;
        static const int energy_to_attack_;
        static const int energy_to_heal_;
        static const int hp_to_get_healed_;


        void rank_up();
        void check_negativity(int value, const std::string& name) const;
        void check_positive(int value, const std::string& name) const;
    
    public:
        Robot(int max_health, int max_energy, int attack, int speed, int exp_to_lvlup, int team, int inital_rank = 1);
        Robot(const Robot& other);
        Robot& operator=(const Robot& other);

        void take_damage(int damage);
        void heal(int healing);
        void restore_energy(int amount);
        bool spend_energy(int energy);
        bool gain_exp(int exp);
        bool interact_with(Robot& other);
        void set_remain_pass_diff(int difficulty);
        void reduce_remain_pass_diff();
        void add_ability(std::unique_ptr<IAbility> ability);
        void use_ability(std::size_t index, AbilityContext& context);
        void upgrade_ability(std::size_t ability);
        void add_status(std::unique_ptr<IStatus> status);
        void process_statuses();
        bool can_move();
        bool can_use_ability();
        bool has_status(const std::string& name) const;
        void clear_statuses();

        int get_health() const;
        int get_max_health() const;
        int get_energy() const;
        int get_max_energy() const;
        int get_cur_exp() const;
        int get_exp_to_lvlup() const;
        int get_attack() const;
        int get_speed() const;
        int get_rank() const;
        int get_team() const;
        int get_remain_pass_diff() const;
        std::size_t get_abilities_count() const;
        const IAbility& get_ability(std::size_t index) const;
        bool has_ability(const std::string& name) const;
        std::size_t get_statuses_count() const;
        const IStatus& get_status(std::size_t index) const;
};

#endif