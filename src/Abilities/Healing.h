#ifndef HEALING_H
#define HEALING_H

#include "IAbility.h"

class Healing : public IAbility{
    private:
        int amount_of_heal_ = 5;
        static const int energy_cost_ = 20;
        static const int upgrade_multiplier_ = 2;
        static const std::string name_;
        int upgrade_level_ = 0;

    public:
        bool use(AbilityContext& context) override;
        void upgrade() override;
        int get_energy_cost() const override;
        std::string get_name() const override;
        int get_range() const override;
        std::unique_ptr<IAbility> clone() const override;
        int get_upgrade_level() const override;
};

#endif