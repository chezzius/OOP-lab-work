#include "Position.h"

Position::Position(int x, int y):
    x_(x),
    y_(y) {

    }

int Position::get_x() const{
    return x_;
}

int Position::get_y() const{
    return y_;
}

void Position::set_new_position(int new_x, int new_y){
    x_ = new_x;
    y_ = new_y;
}