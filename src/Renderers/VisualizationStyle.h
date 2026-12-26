#ifndef VISUALIZATION_STYLE_H
#define VISUALIZATION_STYLE_H

#include <string>

enum class RenderObject{
    Player, Ally, Enemy, Factory, Floor, MediumFloor,
    HardFloor, StatusCell, DoubleStatusCell, Wall
};

class RenderAppearance{
    public:
        char symbol;
        std::string color;
};

#endif
