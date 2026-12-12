#ifndef INFINITE_LEVEL_PRODUCER_H
#define INFINITE_LEVEL_PRODUCER_H

#include "Level.h"
#include "RandomLevelGenerator.h"

class InfiniteLevelProducer{
    private:
        int current_level_ = 0;
        RandomLevelGenerator generator_;

    public:
        explicit InfiniteLevelProducer(int current_level = 0);
        int get_current_level() const;
        bool has_next_level() const;
        Level next_level();
};

#endif