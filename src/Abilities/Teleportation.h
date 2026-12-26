#ifndef TELEPORTATION_H
#define TELEPORTATION_H

#include <string>
#include "IAbility.h"

class Teleportation : public IAbility{
    private:
        int energy_cost_ = 50;
        static const int upgrade_reducer_ = 10;
        static const int radius_ = 5;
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