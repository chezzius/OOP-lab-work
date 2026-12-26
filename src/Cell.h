#ifndef CELL_H
#define CELL_H

#include <vector>
#include <memory>
#include "Statuses/IStatus.h"

class Cell{
    private:
        bool is_passable_;
        int difficulty_of_passing_;
        std::vector<std::unique_ptr<IStatus>> statuses_;

        void validate_difficulty(int difficulty) const;

    public:
        Cell(bool is_passable, int difficulty_of_passing, std::vector<std::unique_ptr<IStatus>> statuses = {});
        Cell(const Cell& other);
        Cell& operator=(const Cell& other);

        bool can_pass() const;
        void change_passing(bool type);
        void change_difficulty_of_passing(int type);
        int get_difficulty_of_passing() const;
        void add_status(std::unique_ptr<IStatus> status);
        bool has_statuses() const;
        std::unique_ptr<IStatus> take_random_status();
        std::size_t get_statuses_count() const;
        const IStatus& get_status(std::size_t index) const;
};

#endif