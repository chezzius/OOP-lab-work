#ifndef APP_H
#define APP_H

#include "../Inputer/InputHandler.h"
#include "../Renderers/ConfiguredRenderer.h"
#include "../Renderers/FileVisualization.h"
#include "../Renderers/DefaultVisualization.h"
#include <functional>
#include "../Savings/GameMode.h"

template<typename LevelProducer>
class Game;
class SavedGame;

class App{
    private:
        InputHandler input_;
        using Visualization = FileVisualization; // DefaultVisualization
        ConfiguredRenderer<Visualization> renderer_;
        bool app_runs_ = true;

        void new_game();
        void load_game();

    public:
        App();
        void run();
        std::function<void()> pending_game_;
        template<typename LevelProducer>
        void run_game(Game<LevelProducer>& game, GameMode mode, int level_offset = 0);
        template<typename LevelProducer>
        void queue_game(LevelProducer producer, const SavedGame& save, int level_offset = 0);
};

#endif