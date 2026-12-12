#ifndef SHIELD_H
#define SHIELD_H

#include "IStatus.h"

class Shield : public IStatus{
    private:
        int defenced_;
    public:
        Shield(int shield);
        
        std::string get_name() const override;
        bool blocks_movement() override;
        bool blocks_ability() override;
        int process_damage(int damage) override;
        void process_turn(Robot&) override;
        bool is_finished() const override;
        std::unique_ptr<IStatus> clone() const override;
        void merge(const IStatus& other) override;
        int get_state_value() const override;
};

#endif