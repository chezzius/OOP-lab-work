#include "InfiniteLevelProducer.h"
#include <stdexcept>

InfiniteLevelProducer::InfiniteLevelProducer(int current_level):
    current_level_(current_level){
    if(current_level < 0){
        throw std::invalid_argument("Invalid infinite level number");
    }
}

bool InfiniteLevelProducer::has_next_level() const{
    return true;
}

Level InfiniteLevelProducer::next_level(){
    Level level = generator_.generate(current_level_ + 1);
    ++current_level_;
    return level;
}

int InfiniteLevelProducer::get_current_level() const{
    return current_level_;
}