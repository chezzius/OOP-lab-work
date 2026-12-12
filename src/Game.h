#ifndef GAME_H
#define GAME_H

#include <vector>
#include <cstddef>
#include <string>
#include <functional>
#include "Robot.h"
#include "Position.h"
#include "GameField.h"
#include "Factory.h"
#include "Renderers/GameViewData.h"
#include "Renderers/IRenderer.h"
#include "Levels/Level.h"
#include "Inputer/InputHandler.h"
#include "Menus/MenuActions.h"

template<typename LevelProducer>
class Game{
    private:
        Robot player_;
        LevelProducer producer_;
        Level level_;
        std::string last_message_;
        bool game_runs_;
        bool needs_initial_ability_ = true;

        const int energy_to_restore_ = 10;

        using PauseAction = std::function<bool(MenuActions, const Game&)>;
        void player_moves(IRenderer& renderer, InputHandler& input, const PauseAction& pause_action);
        void robot_moves(std::size_t robot_index);
        void energy_restore();
        std::size_t find_robot_index(int x, int y) const;
        bool victory_check() const;
        bool defeat_check() const;
        bool factory_blocks(int x, int y) const;
        bool spawn_cell_free(int x, int y) const;
        void spawn_robot();
        void choose_start_ability(IRenderer& renderer, InputHandler& input);
        void choose_ability(IRenderer& render, InputHandler& input);
        void give_enemy_ability(Robot& robot);
        void enemy_use_ability(std::size_t robot_index);
        void choose_rank_up_reward(IRenderer& renderer, InputHandler& input);
        void rank_up_choice(IRenderer& renderer, InputHandler& input);
        void choose_view_mode(IRenderer& renderer, InputHandler& input);

    public:
        Game(Robot player, LevelProducer producer);
        Game(Robot player, LevelProducer producer, Level level);

        const GameField& get_field() const;
        const Robot& get_player() const;
        const Position& get_player_position() const;
        const std::vector<Robot>& get_robots() const;
        const std::vector<Position>& get_robot_positions() const;
        const Factory& get_factory() const;
        const std::string& get_last_msg() const;
        GameViewData get_data() const;
        const Level& get_level() const;
        const LevelProducer& get_producer() const;

        void game_start(IRenderer& renderer, InputHandler& input, const PauseAction& pause_action);
};

#include "Game.tpp"
#endif