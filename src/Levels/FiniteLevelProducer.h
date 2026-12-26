#ifndef FINITE_LEVEL_PRODUCER_H
#define FINITE_LEVEL_PRODUCER_H

#include <stdexcept>
#include "Level.h"
#include "RandomLevelGenerator.h"

template<int MaxLevels>
class FiniteLevelProducer{
    private:
        static_assert(MaxLevels > 0, "MaxLevels must be positive");

        int current_level_ = 0;
        RandomLevelGenerator generator_;
    
    public:
        explicit FiniteLevelProducer(int current_level = 0):
            current_level_(current_level){
            if(current_level < 0 || current_level > MaxLevels){
                throw std::invalid_argument("Invalid finite level number");
            }
        }
        bool has_next_level() const{
            return current_level_ < MaxLevels;
        }
        Level next_level(){
            if(!has_next_level()){
                throw std::out_of_range("No more levels");
            }

            Level level =  generator_.generate(current_level_ + 1);
            current_level_++;

            return level;
        }
        int get_current_level() const{
            return current_level_;
        }
};

#endif