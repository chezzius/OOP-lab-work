#ifndef BURNING_H
#define BURNING_H

#include "IStatus.h"

class Burning : public IStatus{
    private:
        int turns_left_;
        static const int damage_ = 5;
    public:
        Burning(int turns);

        std::string get_name() const override;
        bool blocks_movement() override;
        bool blocks_ability() override;
        int process_damage(int damage) override;
        void process_turn(Robot& robot) override;
        bool is_finished() const override;
        std::unique_ptr<IStatus> clone() const override;
        void merge(const IStatus& other) override;
        int get_state_value() const override;
};

#endif