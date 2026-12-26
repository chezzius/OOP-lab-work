#ifndef POSITION_H
#define POSITION_H

class Position{
    private:
        int x_;
        int y_;
    
    public:
        Position(int x, int y);

        int get_x() const;
        int get_y() const;
        void set_new_position(int new_x, int new_y);
};

#endif