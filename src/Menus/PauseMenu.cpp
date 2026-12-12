#include "PauseMenu.h"

MenuActions PauseMenu::run(InputHandler& input){
    int choice = input.get_user_int_choice();
    while(choice < 1 || choice > 4){
        choice = input.get_user_int_choice();
    }

    switch(choice){
        case 1:
            return MenuActions::Continue;
        case 2:
            return MenuActions::Save;
        case 3:
            return MenuActions::Load;
        case 4: 
            return MenuActions::MainMenu;
    }

    throw std::invalid_argument("Incorrect menu choice ");
}