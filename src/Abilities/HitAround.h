#ifndef HIT_AROUND_H
#define HIT_AROUND_H

#include <string>
#include "IAbility.h"

class HitAround : public IAbility{
    private:
        int radius_ = 1;
        static const int damage_ = 10;
        static const int energy_cost_ = 30;
        static const int upgrade_addition_ = 1;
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