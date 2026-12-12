#include <cstdlib>
#include <ctime>
#include <utility>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>
#include "App.h"
#include "../Robot.h"
#include "../Game.h"
#include "../Levels/FiniteLevelProducer.h"
#include "../Levels/InfiniteLevelProducer.h"
#include "../Levels/FileLevelProducer.h"
#include "../Savings/SaveManager.h"
#include "../Savings/SavedGame.h"

App::App():
    input_("binds.txt")
    /// renderer_(FileVisualization("visualization.txt")) 
    {
        std::srand(std::time(nullptr));
    }

template<typename LevelProducer>
void App::run_game(Game<LevelProducer>& game, GameMode mode, int level_offset){
    game.game_start(renderer_, input_, [this, mode, level_offset](MenuActions action, const Game<LevelProducer>& current){
            if(action == MenuActions::Load){
                load_game();
                return true;
            }

            const auto& producer = current.get_producer();
            std::vector<Level> remaining;
            if constexpr(std::is_same_v<LevelProducer, FileLevelProducer>){
                remaining = producer.get_remaining_levels();
            }

            int current_level = level_offset + static_cast<int>(producer.get_current_level());
            SavedGame save(mode, current_level, current.get_player(), current.get_level(), std::move(remaining));

            SaveManager manager;
            manager.save("save.txt", save);
            return false;
        });
}

template<typename LevelProducer>
void App::queue_game(LevelProducer producer, const SavedGame& save, int level_offset){
    Game<LevelProducer> game(save.get_player(), std::move(producer), save.get_level());
    pending_game_ = [this, game = std::move(game), mode = save.get_mode(), level_offset]() mutable{
        run_game(game, mode, level_offset);
    };
}

void App::run(){
    std::string menu_error;

    while(app_runs_){
        try{
            renderer_.render_main_menu();

            if(!menu_error.empty()){
                renderer_.render_error(menu_error);
                menu_error.clear();
            }

            if(!input_.are_binds_valid()){
                renderer_.render_config_warn();
            }

            int choice = input_.get_user_int_choice();
            switch(choice){
                case 1:
                    new_game();
                    break;
                case 2:
                    load_game();
                    break;
                case 3:
                    app_runs_ = false;
                    break;
                default:
                    break;
            }
            while(pending_game_){
                auto next_game = std::exchange(pending_game_, {});
                next_game();
            }
        }
        catch(const std::exception& e){
            menu_error = e.what();
        }
    }
}

void App::new_game(){
    renderer_.render_new_game_options();

    
    int choice = input_.get_user_int_choice();
    
    while(choice < 1 || choice > 3){
        choice = input_.get_user_int_choice();
    }

    Robot player(120, 120, 20, 1, 30, 0);
    
    switch(choice){
        case 1: {
            FiniteLevelProducer<3> producer;
            Game<FiniteLevelProducer<3>> game(player, producer);
            run_game(game, GameMode::Finite);
            break;
        }
        case 2: {
            InfiniteLevelProducer producer;
            Game<InfiniteLevelProducer> game(player, producer);
            run_game(game, GameMode::Infinite);
            break;
        }
        case 3: {
            FileLevelProducer producer("levels.txt");
            Game<FileLevelProducer> game(player, producer);
            run_game(game, GameMode::File);
            break;
        }
    }

}

void App::load_game(){
    SaveManager manager;
    SavedGame save = manager.load("save.txt");
    int current_level = save.get_current_level();

    switch(save.get_mode()){
        case GameMode::Finite:
            queue_game(FiniteLevelProducer<3>(current_level), save);
            break;

        case GameMode::Infinite:
            queue_game(InfiniteLevelProducer(current_level), save);
            break;

        case GameMode::File:{
            const auto& remaining = save.get_remaining_levels();
            if(remaining.size() > static_cast<std::size_t>(
                    std::numeric_limits<int>::max() - current_level)){
                throw std::runtime_error("Invalid file level number");
            }
            queue_game(FileLevelProducer(remaining), save, current_level);
            break;
        }
    }
}