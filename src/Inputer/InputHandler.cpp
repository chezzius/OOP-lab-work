#include <iostream>
#include <limits>
#include <fstream>
#include <stdexcept>
#include "InputHandler.h"

InputHandler::InputHandler(const std::string& filename){
    std::ifstream file(filename);

    if(!file.is_open()){
        flag_ = 0;
    }

    if(flag_){
        std::string word;
        try{
            read_commands(file);
        }
        catch(const std::invalid_argument& e){
            flag_ = 0;
        }
    } 
    
    if(!flag_){
        /// как-то оповестить об этом пользователя
        set_default_binds();
    }
}

void InputHandler::read_commands(std::istream& input){
    std::string keyword;
    char bind;

    commands_set_.clear();

    while(input >> keyword >> bind){
        Commands command = string_is_in_coms(keyword);
        if(binds_.find(bind) != binds_.end() || commands_set_.find(command) != commands_set_.end()){
            throw std::invalid_argument("Bind setting file incorrect");
        }

        commands_set_.insert(command);
        binds_[bind] = command;
    }

    if(binds_.size() != binds_amount_ || commands_set_.size() != binds_amount_){
        throw std::invalid_argument("Bind setting file incorrect");
    }

    
}

Commands InputHandler::string_is_in_coms(std::string string){
    if(string == "Up"){ return Commands::Up; }
    if(string == "Down"){ return Commands::Down; }
    if(string == "Left"){ return Commands::Left; }
    if(string == "Right"){ return Commands::Right; }
    if(string == "Abilities"){ return Commands::Abilities; }
    if(string == "Viewmode"){ return Commands::Viewmode; }
    if(string == "Menu"){ return Commands::Menu; }
    
    throw std::invalid_argument("Bind setting file incorrect");
}

void InputHandler::set_default_binds(){
    binds_.clear();

    binds_['w'] = Commands::Up;
    binds_['s'] = Commands::Down;
    binds_['a'] = Commands::Left;
    binds_['d'] = Commands::Right;
    binds_['e'] = Commands::Abilities;
    binds_['v'] = Commands::Viewmode;
    binds_['m'] = Commands::Menu;
}

Commands InputHandler::get_user_command(){
    char command;
    while(std::cin >> command){
        if(binds_.find(command) == binds_.end()){
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        else{
            return binds_[command];
        }
    }

    throw std::runtime_error("Input stream closed");
}

int InputHandler::get_user_int_choice(){
    int number;
    while(!(std::cin >> number)){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return number;
}

bool InputHandler::are_binds_valid() const{
    return flag_;
}