#ifndef GAME_FIELD_H
#define GAME_FIELD_H

#include <vector>
#include <string>
#include <memory>
#include "Cell.h"

class GameField{
    private:
        friend class SaveManager;
        GameField(int height, int width, std::vector<std::vector<Cell>> cells);
        
        int height_;
        int width_;
        static const int min_height_;
        static const int max_height_;
        static const int min_width_;
        static const int max_width_;

        std::vector<std::vector<Cell>> field_;

        void valid_check(int height, int width, int status_chance, int second_status_chance);
        void create_field(int height, int width, int status_chance, int second_status_chance);
        void coordinates_correctivity(int x, int y) const;

    public:
        GameField(int height, int width, int status_chance = 25, int second_status_chance = 5);

        int get_height() const;
        int get_width() const;
        int get_cell_difficulty(int x, int y) const;
        bool check_coordinates(int x, int y) const;
        bool check_passable(int x, int y) const;
        void change_passing(int x, int y, bool is_passable);
        void change_difficulty_of_passing(int x, int y, int type);
        std::unique_ptr<IStatus> take_status(int x, int y);
        std::unique_ptr<IStatus> create_random_status();
        std::size_t cell_has_status(int x, int y) const;
};

#endif