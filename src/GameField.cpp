#include <stdexcept>
#include "GameField.h"
#include "Statuses/Burning.h"
#include "Statuses/Slow.h"
#include "Statuses/Overload.h"
#include "Statuses/Shield.h"

const int GameField::min_height_ = 5;
const int GameField::max_height_ = 15;
const int GameField::min_width_ = 5;
const int GameField::max_width_ = 15;

void GameField::valid_check(int height, int width, int status_chance, int second_status_chance){
    if(height < min_height_ || height > max_height_ || width < min_width_ || width > max_width_){
        throw std::invalid_argument("Incorrect range");
    }
    if(second_status_chance < 0 || status_chance < 0 || second_status_chance > status_chance || status_chance > 100){
        throw std::invalid_argument("Incorrect status chances");
    }
}

void GameField::create_field(int height, int width, int status_chance, int second_status_chance){
    for(int y = 0; y < height; y++){
        std::vector<Cell> row;

        for(int x = 0; x < width; x++){
            Cell cell(true, 1);
            int roll = std::rand() % 100;
            if(roll >= 100 - status_chance){
                cell.add_status(create_random_status());
            }
            if(roll >= 100 - second_status_chance){
                cell.add_status(create_random_status());
            }

            row.push_back(cell);
        }

        field_.push_back(row);
    }
}

void GameField::coordinates_correctivity(int x, int y) const{
    if(check_coordinates(x, y) == false){
        throw std::invalid_argument("Coordinates are incorrect");
    }
}

GameField::GameField(int height, int width, int status_chance, int second_status_chance):
    height_(height),
    width_(width){
        valid_check(height, width, status_chance, second_status_chance);
        create_field(height, width, status_chance, second_status_chance);
    }

GameField::GameField(int height, int width, std::vector<std::vector<Cell>> cells):
    height_(height),
    width_(width),
    field_(std::move(cells)) {}

bool GameField::check_coordinates(int x, int y) const{
    if(x < width_ && x >= 0 && y < height_ && y >= 0){
        return true;
    }

    return false;
}

bool GameField::check_passable(int x, int y) const{
    coordinates_correctivity(x, y);
    return field_[y][x].can_pass();
}

void GameField::change_passing(int x, int y, bool is_passable){
    coordinates_correctivity(x, y);
    field_[y][x].change_passing(is_passable);
}

void GameField::change_difficulty_of_passing(int x, int y, int type){
    coordinates_correctivity(x, y);
    field_[y][x].change_difficulty_of_passing(type);
}

std::unique_ptr<IStatus> GameField::take_status(int x, int y){
    coordinates_correctivity(x, y);
    return field_[y][x].take_random_status();   
}

std::unique_ptr<IStatus> GameField::create_random_status(){
    int random = std::rand() % 4;
    switch(random){
        case 0:
            return std::make_unique<Burning>(3);
        case 1:
            return std::make_unique<Slow>(1);
        case 2:
            return std::make_unique<Overload>();
        case 3:
            return std::make_unique<Shield>(30);
    }

    return nullptr;
}

std::size_t GameField::cell_has_status(int x, int y) const{
    coordinates_correctivity(x, y);
    return field_[y][x].get_statuses_count();
}

int GameField::get_height() const{
    return height_;
}

int GameField::get_width() const{
    return width_;
}

int GameField::get_cell_difficulty(int x, int y) const{
    coordinates_correctivity(x, y);
    return field_[y][x].get_difficulty_of_passing();
}