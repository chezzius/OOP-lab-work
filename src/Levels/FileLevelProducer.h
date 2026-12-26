#ifndef FILE_LEVEL_PRODUCER_H
#define FILE_LEVEL_PRODUCER_H

#include <vector>
#include <string>
#include <istream>
#include "Level.h"

class FileLevelProducer{
    private:
        std::size_t current_level_ = 0;
        std::vector<Level> levels_;

        Level read_level(std::istream& input);

    public:
        FileLevelProducer(const std::string& filename);
        explicit FileLevelProducer(std::vector<Level> remaining_levels);

        bool has_next_level() const;
        Level next_level();
        std::size_t get_current_level() const;
        std::vector<Level> get_remaining_levels() const;
};

#endif