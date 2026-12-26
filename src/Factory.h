#ifndef FACTORY_H
#define FACTORY_H

#include "Robot.h"

class Factory{
    private:
        friend class SaveManager; 
        int x_;
        int y_;
        int spawn_interval_;
        int turns_passed_;
        int robot_rank_;

        void give_enemy_ability(Robot& robot) const;

    public:
        Factory(int x, int y, int spawn_interval, int robot_rank = 1);

        static constexpr int max_robot_rank = 27;
        
        bool next_turn();
        bool occupies(int x, int y) const;

        Robot create_robot() const;

        int get_x() const;
        int get_y() const;
};

#endif