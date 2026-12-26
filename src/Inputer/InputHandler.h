#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <map>
#include <set>
#include <string>
#include <vector>
#include <istream>
#include "Commands.h"

class InputHandler{
    private:
        std::map<char, Commands> binds_;
        int flag_ = 1;
        std::set<Commands> commands_set_;
        std::size_t binds_amount_ = 7;

        void read_commands(std::istream& input);
        void set_default_binds();
        Commands string_is_in_coms(std::string string);

    public:
        InputHandler(const std::string& filename);

        Commands get_user_command();
        int get_user_int_choice();
        bool are_binds_valid() const;
};

#endif