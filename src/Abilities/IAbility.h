#ifndef I_ABILITY_H
#define I_ABILITY_H

#include <string>
#include <memory>
#include "AbilityContext.h"

class IAbility{
    public:
        virtual bool use(AbilityContext& context) = 0;
        virtual void upgrade() = 0;
        virtual int get_energy_cost() const = 0;
        virtual std::string get_name() const = 0;
        virtual int get_range() const = 0;
        virtual std::unique_ptr<IAbility> clone() const = 0;
        virtual int get_upgrade_level() const = 0;

        virtual ~IAbility() = default;
};

#endif