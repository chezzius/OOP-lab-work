#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

#include "MenuActions.h"
#include "../Inputer/InputHandler.h"

class PauseMenu{
    public:
        MenuActions run(InputHandler& input);

};

#endif