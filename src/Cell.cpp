#include <stdexcept>
#include <cstdlib>
#include "Cell.h"

void Cell::validate_difficulty(int difficulty) const{
    if(difficulty <= 0){
        throw std::invalid_argument("Cell difficulty must be positive");
    }
}

Cell::Cell(bool is_passable, int difficulty_of_passing, std::vector<std::unique_ptr<IStatus>> statuses):
    is_passable_(is_passable),
    difficulty_of_passing_(difficulty_of_passing),
    statuses_(std::move(statuses)) {
        validate_difficulty(difficulty_of_passing);
    }

Cell::Cell(const Cell& other):
    is_passable_(other.is_passable_),
    difficulty_of_passing_(other.difficulty_of_passing_),
    statuses_() {
        for(const auto& status : other.statuses_){
            statuses_.push_back(status->clone());
        }
    }

Cell& Cell::operator=(const Cell& other){
    if(this == &other){
        return *this;
    }

    is_passable_ = other.is_passable_;
    difficulty_of_passing_ = other.difficulty_of_passing_;
    statuses_.clear();

    for(const auto& status : other.statuses_){
        statuses_.push_back(status->clone());
    }

    return *this;
}

bool Cell::can_pass() const{
    return is_passable_;
}

void Cell::change_passing(bool type){
    is_passable_ = type;
}

void Cell::change_difficulty_of_passing(int type){
    validate_difficulty(type);
    difficulty_of_passing_ = type;
}

int Cell::get_difficulty_of_passing() const{
    return difficulty_of_passing_;
}

void Cell::add_status(std::unique_ptr<IStatus> status){
    if(statuses_.size() < 2){
        statuses_.push_back(std::move(status));
    }
}

bool Cell::has_statuses() const{
    return !statuses_.empty();
}

std::unique_ptr<IStatus> Cell::take_random_status(){
    if(statuses_.empty()){
        return nullptr;
    }

    std::size_t status_index = std::rand() % statuses_.size();

    std::unique_ptr<IStatus> status = std::move(statuses_[status_index]);

    statuses_.erase(statuses_.begin() + status_index);

    return status;
}

std::size_t Cell::get_statuses_count() const{
    return statuses_.size();   
}

const IStatus& Cell::get_status(std::size_t index) const {
    return *statuses_.at(index);
}