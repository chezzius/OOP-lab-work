#ifndef LONG_DISTANCE_HIT_H
#define LONG_DISTANCE_HIT_H

#include <string>
#include "IAbility.h"

class LongDistanceHit : public IAbility{
    private:
        int damage_ = 10;
        static const int radius_ = 3;
        static const int energy_cost_ = 30;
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