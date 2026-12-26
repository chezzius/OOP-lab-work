#ifndef I_RENDERER_H
#define I_RENDERER_H

#include <string>
#include "GameViewData.h"
#include "ViewMode.h"

class IRenderer{
    public:
        virtual void render(const GameViewData& data) const = 0;
        virtual void render_victory() const = 0;
        virtual void render_defeat() const = 0;
        virtual void set_view_mode(ViewMode mode) = 0;
        virtual void render_pause_menu(const GameViewData& data) const = 0;
        virtual void render_main_menu() const = 0;
        virtual void render_new_game_options() const = 0;
        virtual void render_error(const std::string& msg) const = 0;
        virtual void render_config_warn() const = 0;

        virtual ~IRenderer() = default;
};

#endif