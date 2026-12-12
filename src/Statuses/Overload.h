#ifndef OVERLOAD_H
#define OVERLOAD_H

#include "IStatus.h"

class Overload : public IStatus{
    private:
        bool active_ = true;
    public:
        Overload() = default;
        explicit Overload(bool active) : active_(active) {}
        std::string get_name() const override;
        bool blocks_movement() override;
        bool blocks_ability() override;
        int process_damage(int damage) override;
        void process_turn(Robot&) override;
        bool is_finished() const override;
        std::unique_ptr<IStatus> clone() const override;
        void merge(const IStatus&) override;
        int get_state_value() const override;
};

#endif 