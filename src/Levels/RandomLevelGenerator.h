#ifndef RANDOM_LEVEL_GENERATOR_H
#define RANDOM_LEVEL_GENERATOR_H

#include <vector>
#include "Level.h"

class RandomLevelGenerator{
    private:
        const int factory_spawn_interval_ = 30;
        const int max_amount_of_robots_ = 9;

        std::vector<Position> get_free_positions(const GameField& field, const Factory& factory);

    public:
        Level generate(int level_number);
};

#endif