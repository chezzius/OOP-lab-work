#include "FileVisualization.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {
    RenderObject parse_object(const std::string& name){
        if(name == "player") return RenderObject::Player;
        if(name == "ally") return RenderObject::Ally;
        if(name == "enemy") return RenderObject::Enemy;
        if(name == "factory") return RenderObject::Factory;
        if(name == "floor") return RenderObject::Floor;
        if(name == "medium_floor") return RenderObject::MediumFloor;
        if(name == "hard_floor") return RenderObject::HardFloor;
        if(name == "status_cell") return RenderObject::StatusCell;
        if(name == "double_status_cell") return RenderObject::DoubleStatusCell;
        if(name == "wall") return RenderObject::Wall;
        throw std::invalid_argument("Unknown visualization object");
    }

    std::string parse_color(const std::string& name){
        if(name == "none") return "";
        if(name == "red") return "\033[31m";
        if(name == "green") return "\033[32m";
        if(name == "yellow") return "\033[33m";
        if(name == "blue") return "\033[34m";
        if(name == "purple") return "\033[35m";
        if(name == "cyan") return "\033[36m";
        if(name == "white") return "\033[37m";
        if(name == "gray") return "\033[90m";
        throw std::invalid_argument("Unknown visualization color");
    }
}

FileVisualization::FileVisualization(const std::string& filename){
    std::ifstream file(filename);
    if(!file){
        throw std::runtime_error("Cannot open visualization config");
    }

    std::string line;
    int line_number = 0;
    while (std::getline(file, line)){
        ++line_number;
        std::size_t start = line.find_first_not_of(" \t\r");
        if(start == std::string::npos || line[start] == '#'){
            continue;
        }

        std::istringstream input(line);
        std::string name, symbol_text, color, extra;
        if(!(input >> name >> symbol_text >> color) || (input >> extra)) {
            throw std::invalid_argument("Invalid visualization config line " + std::to_string(line_number));
        }
        RenderObject object = parse_object(name);
        char symbol;
        if(symbol_text == "space"){
            symbol = ' ';
        }
        else if(symbol_text.size() == 1 && symbol_text[0] >= 33 && symbol_text[0] <= 126){
            symbol = symbol_text[0];
        }
        else{
            throw std::invalid_argument("Invalid visualization symbol at line " + std::to_string(line_number));
        }

        if(!appearances_.emplace(object, RenderAppearance{symbol, parse_color(color)}).second){
            throw std::invalid_argument("Duplicate visualization object: " + name);
        }
    }
    if (appearances_.size() != 10){
        throw std::invalid_argument("Visualization config must define all 10 objects");
    }
}

RenderAppearance FileVisualization::appearance(RenderObject object, ViewMode, const RenderAppearance& fallback) const{
    auto found = appearances_.find(object);
    return found == appearances_.end() ? fallback : found->second;
}
