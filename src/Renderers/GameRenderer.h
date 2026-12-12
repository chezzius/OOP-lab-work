#ifndef GAME_RENDERER_H
#define GAME_RENDERER_H

#include <string>
#include "IRenderer.h"
#include "VisualizationStyle.h"

class GameRenderer : public IRenderer{
    private:
        ViewMode mode_;

    protected:
        virtual RenderAppearance cell_appearance(RenderObject object) const;
        ViewMode get_view_mode() const;

    private:

        void clear_screen() const;
        void render_field(const GameViewData& data) const;
        void render_player_stats(const GameViewData& data) const;
        void render_last_msg(const GameViewData& data) const;

    public:
        GameRenderer();
        
        void render(const GameViewData& data) const override;
        void render_victory() const override;
        void render_defeat() const override;
        void set_view_mode(ViewMode mode) override;
        void render_pause_menu(const GameViewData& data) const override;
        void render_main_menu() const override;
        void render_new_game_options() const override;
        void render_error(const std::string& msg) const override;
        void render_config_warn() const override;
};

#endif