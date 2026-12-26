#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <utility>
#include "Game.h"
#include "Abilities/Healing.h"
#include "Abilities/HitAround.h"
#include "Abilities/LongDistanceHit.h"
#include "Abilities/Teleportation.h"
#include "Menus/PauseMenu.h"

template<typename LevelProducer>
Game<LevelProducer>::Game(Robot player, LevelProducer producer):
    player_(player),
    producer_(producer),
    level_(producer_.next_level()),
    last_message_(""),
    game_runs_(true) {

    }

template<typename LevelProducer>
Game<LevelProducer>::Game(Robot player, LevelProducer producer, Level level):
    player_(std::move(player)),
    producer_(std::move(producer)),
    level_(std::move(level)),
    game_runs_(true),
    needs_initial_ability_(false){

    }

template<typename LevelProducer>
bool Game<LevelProducer>::factory_blocks(int x, int y) const{
    return level_.get_factory().occupies(x, y);
}

template<typename LevelProducer>
bool Game<LevelProducer>::spawn_cell_free(int x, int y) const{
    const GameField& field = level_.get_field();
    const Position& player_position = level_.get_player_position();
    const std::vector<Robot>& robots = level_.get_robots();
    const std::vector<Position>& robot_positions = level_.get_robot_positions();

    if(not field.check_coordinates(x, y)){
        return false;
    }
    if(not field.check_passable(x, y)){
        return false;
    }
    
    if(level_.get_factory().occupies(x, y)){
        return false;
    }

    if(player_position.get_x() == x && player_position.get_y() == y){
        return false;
    }
    for(std::size_t i = 0; i < robots.size(); i++){
        if(robots[i].get_health() != 0 && robot_positions[i].get_x() == x && robot_positions[i].get_y() == y){
            return false;
        }
    }

    return true;
}

template<typename LevelProducer>
void Game<LevelProducer>::spawn_robot(){
    int fx = level_.get_factory().get_x();
    int fy = level_.get_factory().get_y();

    for(int y = fy - 1; y <= fy + 2; y++){
        for(int x = fx - 1; x <= fx + 2; x++){
            if(spawn_cell_free(x, y)){
                level_.add_robot(x, y);
                return;
            }
        }
    }
}

template<typename LevelProducer>
void Game<LevelProducer>::choose_start_ability(IRenderer& renderer, InputHandler& input){
    last_message_ = "1 - Healing; 2 - Hit Around; 3 - Long Distance Hit; 4 - Teleportation";
    renderer.render(get_data());

    int choice = input.get_user_int_choice();
    
    while(choice < 1 || choice > 4){
        last_message_ = "1 - Healing; 2 - Hit Around; 3 - Long Distance Hit; 4 - Teleportation\n Invalid ability, try again"; 
        renderer.render(get_data());
        choice = input.get_user_int_choice();
    }

    switch(choice){
        case 1:
            player_.add_ability(std::make_unique<Healing>());
            break;
        case 2:
            player_.add_ability(std::make_unique<HitAround>());
            break;
        case 3:
            player_.add_ability(std::make_unique<LongDistanceHit>());
            break;
        case 4: 
            player_.add_ability(std::make_unique<Teleportation>());
            break;
        default:
            last_message_ = "Invalid ability";
            break;
    }

    last_message_.clear();
    renderer.render(get_data());
}

template<typename LevelProducer>
void Game<LevelProducer>::choose_ability(IRenderer& renderer, InputHandler& input){
    last_message_.clear();

    std::string msg;

    for(std::size_t i = 0; i < player_.get_abilities_count(); i++){
        msg += std::to_string(i+1) + " - " + player_.get_ability(i).get_name() + "; ";
    }

    last_message_ = msg;
    renderer.render(get_data());

    int choice = input.get_user_int_choice();

    while(choice < 1 || choice > static_cast<int>(player_.get_abilities_count())){
        last_message_ = msg + "\nInvalid ability";
        renderer.render(get_data());
        choice = input.get_user_int_choice();
    }

    std::size_t ability_index = choice - 1;

    AbilityContext context{
        -1,
        -1,
        -1,
        level_.get_field(),
        player_,
        level_.get_changing_player_position(),
        level_.get_changing_robots(),
        level_.get_changing_robot_positions()
    };

    const Position& player_position = level_.get_player_position();
    const std::vector<Robot>& robots = level_.get_robots();
    const std::vector<Position>& robot_positions = level_.get_robot_positions();

    std::string ability_name = player_.get_ability(ability_index).get_name();
    if(ability_name == "Long Distance Hit"){
        last_message_ = "Choose target robot: \n";
        std::vector<int> available_robots;
        int radius = player_.get_ability(ability_index).get_range();
        for(int x = player_position.get_x() - radius; x <= player_position.get_x() + radius; x++){
            for(int y = player_position.get_y() - radius; y <= player_position.get_y() + radius; y++){
                for(std::size_t i = 0; i < robots.size(); i++){
                    if(robot_positions[i].get_x() == x && robot_positions[i].get_y() == y){
                        if(robots[i].get_health() != 0){
                            available_robots.push_back(i);
                        }
                    }
                }
            }
        }

        for(std::size_t i = 0; i < available_robots.size(); i++){
            last_message_ += std::to_string(i + 1) + 
                " - Robot at (" + 
                std::to_string(robot_positions[available_robots[i]].get_x()) + 
                ", " + 
                std::to_string(robot_positions[available_robots[i]].get_y()) + 
                ")\n"; 
        }

        renderer.render(get_data());

        int target = input.get_user_int_choice();
        if(target < 1 || target > static_cast<int>(available_robots.size())){
            last_message_ = "Invalid target";
            return;
        }

        context.target_index = available_robots[target - 1];
    }

    else if(ability_name == "Teleportation"){
        last_message_ = "Enter target x and y: ";
        renderer.render(get_data());      
        
        context.target_x = input.get_user_int_choice();
        context.target_y = input.get_user_int_choice();
    }

    player_.use_ability(ability_index, context);
    last_message_.clear();
}

template<typename LevelProducer>
void Game<LevelProducer>::enemy_use_ability(std::size_t robot_index){
    if(std::rand() % 3 != 0){
        return;
    }

    Robot& robot = level_.get_robot_by_ind(robot_index);
    Position& robot_position = level_.get_robot_position_by_ind(robot_index);
    if(robot.get_abilities_count() == 0){
        return;
    }

    const IAbility& ability = robot.get_ability(0);

    AbilityContext context{
        -1,
        -1,
        -1,
        level_.get_field(),
        robot,
        robot_position,
        level_.get_changing_robots(),
        level_.get_changing_robot_positions()
    };

    if(ability.get_name() == "Healing"){
        if(robot.get_health() < robot.get_max_health() - 20){
            robot.use_ability(0, context);
        }
        
        return;
    }
    if(ability.get_name() == "Teleportation"){
        int radius = ability.get_range();
        int robot_x = robot_position.get_x();
        int robot_y = robot_position.get_y();

        std::vector<Position> available_positions;

        for(int x = robot_x - radius; x <= robot_x + radius; x++){
            for(int y = robot_y - radius; y <= robot_y + radius; y++){
                if(spawn_cell_free(x, y)){
                    available_positions.push_back(Position(x, y));
                }
            }
        }

        if(available_positions.empty()){
            return;    
        }

        std::size_t target = std::rand() % available_positions.size();
        context.target_x = available_positions[target].get_x();
        context.target_y = available_positions[target].get_y();

        robot.use_ability(0, context);
    }
}

template<typename LevelProducer>
void Game<LevelProducer>::rank_up_choice(IRenderer& renderer, InputHandler& input){
    last_message_.clear();
    std::string msg;
    for(std::size_t i = 0; i < player_.get_abilities_count(); i++){
        msg += std::to_string(i + 1) + " - " + player_.get_ability(i).get_name() + "; ";
    }   
    last_message_ = msg;
    renderer.render(get_data());

    int choice = input.get_user_int_choice();
    while(choice < 1 || choice > static_cast<int>(player_.get_abilities_count())){
        last_message_ = msg + "\n Invalid ability, try again";
        renderer.render(get_data());
        choice = input.get_user_int_choice();
    }

    std::size_t ability_index = choice - 1;
    player_.upgrade_ability(ability_index);
}

template<typename LevelProducer>
void Game<LevelProducer>::choose_rank_up_reward(IRenderer& renderer, InputHandler& input){
    if(player_.get_abilities_count() < 4){
        last_message_ =  "1 - Take new ability; 2 - Upgrade existing abilty";
        renderer.render(get_data());

        int choice = input.get_user_int_choice();
        std::vector<std::string> available_abilities;

        if(!player_.has_ability("Healing")){
            available_abilities.push_back("Healing");
        }
        if(!player_.has_ability("Hit Around")){
            available_abilities.push_back("Hit Around");
        }
        if(!player_.has_ability("Long Distance Hit")){
            available_abilities.push_back("Long Distance Hit");
        }
        if(!player_.has_ability("Teleportation")){
            available_abilities.push_back("Teleportation");
        }

        last_message_.clear();

        while(choice < 1 || choice > 2){
            last_message_ = "1 - Take new ability; 2 - Upgrade existing abilty\n Invalid input, try again";
            renderer.render(get_data());
            choice = input.get_user_int_choice();
        }

        last_message_.clear();

        if(choice == 1){
            std::string msg;
            for(std::size_t i = 0; i < available_abilities.size(); i++){
                msg += std::to_string(i + 1) + " - " + available_abilities[i] + "; ";
            }
            last_message_ = msg;
            renderer.render(get_data());

            int second_choice = input.get_user_int_choice();

            while(second_choice < 1 || second_choice > static_cast<int>(available_abilities.size())){
                last_message_ = msg + "\n Invalid ability, try again";
                renderer.render(get_data());
                second_choice = input.get_user_int_choice();
            }

            std::string chosen_ability = available_abilities[second_choice - 1];
            if(chosen_ability == "Healing"){
                player_.add_ability(std::make_unique<Healing>());
            }
            else if(chosen_ability == "Hit Around"){
                player_.add_ability(std::make_unique<HitAround>());
            }
            else if(chosen_ability == "Long Distance Hit"){
                player_.add_ability(std::make_unique<LongDistanceHit>());
            }
            else if(chosen_ability == "Teleportation"){
                player_.add_ability(std::make_unique<Teleportation>());
            }
        }
        else if(choice == 2){
            rank_up_choice(renderer, input);
        }
    }

    else{
        rank_up_choice(renderer, input);
    }
}

template<typename LevelProducer>
void Game<LevelProducer>::choose_view_mode(IRenderer& renderer, InputHandler& input){
    last_message_ = "Choose View Mode:\n1 - Normal; 2 - Enemies; 3 - Impassable; 4 - Statuses";
    renderer.render(get_data());
    
    int choice = input.get_user_int_choice();

    while(choice < 1 || choice > 4){
        last_message_ = "Choose View Mode:\n1 - Normal; 2 - Enemies; 3 - Impassable; 4 - Statuses\n Invalid Viewmode, try again";
        renderer.render(get_data());
        choice = input.get_user_int_choice();
    }

    switch(choice){
        case 1:
            renderer.set_view_mode(ViewMode::Normal);
            break;
        case 2:
            renderer.set_view_mode(ViewMode::Enemies);
            break;
        case 3:
            renderer.set_view_mode(ViewMode::Impassable);
            break;
        case 4:
            renderer.set_view_mode(ViewMode::Statuses);
            break;
        default:
            last_message_ = "Invalid view mode";
            return;
    }
}

template<typename LevelProducer>
std::size_t Game<LevelProducer>::find_robot_index(int x, int y) const{
    const std::vector<Position>& robot_positions = level_.get_robot_positions();

    for(std::size_t i = 0; i < robot_positions.size(); i++){
        if(robot_positions[i].get_x() == x && robot_positions[i].get_y() == y && level_.get_robots()[i].get_health() != 0){
            return i;
        }
    }
    return level_.get_robots().size();
}

template<typename LevelProducer>
void Game<LevelProducer>::player_moves(IRenderer& renderer, InputHandler& input, const PauseAction& pause_action){
    Position& player_position = level_.get_changing_player_position();

    while(game_runs_){
        last_message_.clear();
        int movement_points = player_.get_speed();
        int new_x = player_position.get_x();
        int new_y = player_position.get_y();
        int dx = 0;
        int dy = 0;

        Commands command = input.get_user_command();

        switch(command){
            case Commands::Up:
                dy = -1;
                break;
            case Commands::Down:
                dy = 1;
                break;
            case Commands::Left:
                dx = -1;
                break;
            case Commands::Right:
                dx = 1;
                break;
            case Commands::Menu: {
                last_message_ = "1 - Continue\n2 - Save\n3 - Load game\n4 - Exit to Main Menu";
                renderer.render_pause_menu(get_data());
                PauseMenu menu;
                MenuActions menu_action = menu.run(input);

                switch(menu_action){
                    case MenuActions::Continue:
                        last_message_.clear();
                        renderer.render(get_data());
                        continue;
                    case MenuActions::Load:
                        try{
                            bool loaded = pause_action(menu_action, *this);

                            if(menu_action == MenuActions::Load && loaded){
                                game_runs_ = false;
                                return;
                            }

                            if(menu_action == MenuActions::Save){
                                last_message_ = "Game saved";
                            }
                        }catch(const std::exception& e){
                            last_message_ = e.what();
                        }

                        renderer.render(get_data());
                        continue;
                    case MenuActions::Save:
                        try{
                            if(pause_action(menu_action, *this)){
                                game_runs_ = false;
                                return;
                            }
                            last_message_ = "Game saved";
                        }catch(const std::exception& e){
                            last_message_ = e.what();
                        }
                        renderer.render(get_data());
                        continue;
                    case MenuActions::MainMenu:
                        game_runs_ = false;
                        return;
                }

                break;
            }
            case Commands::Abilities:
                choose_ability(renderer, input);
                renderer.render(get_data());
                continue;
            case Commands::Viewmode:
                choose_view_mode(renderer, input);
                renderer.render(get_data());
                continue;
            default:
                last_message_ = "You can move the robot only using binds";
                continue;
        }

        if(!player_.can_move()){
            last_message_ = "Movement blocked by Slow";
            return;
        }

        if(player_.get_remain_pass_diff() > 0){
            int remain_diff = player_.get_remain_pass_diff();

            if(remain_diff >= movement_points){
                player_.set_remain_pass_diff(remain_diff - movement_points);
                return;
            }

            movement_points -= remain_diff;
            player_.set_remain_pass_diff(0);
        }

        const GameField& field = level_.get_field();
        std::vector<Robot>& robots = level_.get_changing_robots();

        while(movement_points > 0){
            int next_x = new_x + dx;
            int next_y = new_y + dy;
            if(not field.check_coordinates(next_x, next_y)){
                last_message_ = "The move can't be done";
                break;
            }

            if(not field.check_passable(next_x, next_y)){
                last_message_ = "Robot can't get there!";
                break;
            }

            if(level_.get_factory().occupies(next_x, next_y)){
                last_message_ =  "Robot can't enter the Factory";
                break;
            }

            new_x = next_x;
            new_y = next_y;

            std::size_t robot_index = find_robot_index(new_x, new_y);
            if(robot_index != robots.size()){
                if(player_.interact_with(robots[robot_index])){
                    choose_rank_up_reward(renderer, input);
                }
                if(robots[robot_index].get_team() != player_.get_team()){
                    last_message_ = "Enemy HP: " + std::to_string(robots[robot_index].get_health()) + "/" + std::to_string(robots[robot_index].get_max_health());
                }
                return;
            }
            
            player_position.set_new_position(new_x, new_y);

            auto status = level_.get_changing_field().take_status(new_x, new_y);
            if(status){
                std::string status_name = status->get_name();

                player_.add_status(std::move(status));

                last_message_ = "Status received: " + status_name;
            }

            int difficulty = field.get_cell_difficulty(new_x, new_y);

            if(difficulty > movement_points){
                player_.set_remain_pass_diff(difficulty - movement_points);
                return;
            }

            movement_points -= difficulty;

        }
        return;
    }
}

template<typename LevelProducer>
void Game<LevelProducer>::robot_moves(std::size_t robot_index){
    int direction = std::rand() % 4;

    std::vector<Robot>& robots = level_.get_changing_robots();
    std::vector<Position>& robot_positions = level_.get_changing_robot_positions();
    const Position& player_position = level_.get_player_position();

    if(robots[robot_index].get_health() == 0){
        return;
    }

    enemy_use_ability(robot_index);
    if(!robots[robot_index].can_move()){
        return;
    }
    int movement_points = robots[robot_index].get_speed();

    if(robots[robot_index].get_remain_pass_diff() > 0){
        int remain_diff = robots[robot_index].get_remain_pass_diff();

        if(remain_diff >= movement_points){
            robots[robot_index].set_remain_pass_diff(remain_diff - movement_points);
            return;
        }

        movement_points -= remain_diff;
        robots[robot_index].set_remain_pass_diff(0);
    }

    int new_x = robot_positions[robot_index].get_x();
    int new_y = robot_positions[robot_index].get_y();
    int dx = 0;
    int dy = 0;

    switch(direction){
        case 0: 
            dy = -1;
            break;
        case 1:
            dy = 1;
            break;
        case 2:
            dx = -1;
            break;
        case 3:
            dx = 1;
            break;
    }

    const GameField& field = level_.get_field();

    while(movement_points > 0){
        int next_x = new_x + dx;
        int next_y = new_y + dy;

        if(not field.check_coordinates(next_x, next_y)){
                return;
        }

        if(not field.check_passable(next_x, next_y)){
            return;
        }

        if(level_.get_factory().occupies(next_x, next_y)){
            return;
        }

        std::size_t any_robot_index = find_robot_index(next_x, next_y);
        if(any_robot_index != robots.size()){
            if(any_robot_index != robot_index){
                robots[robot_index].interact_with(robots[any_robot_index]);
            }
            return;
        }

        if(player_position.get_x() == next_x && player_position.get_y() == next_y){
            robots[robot_index].interact_with(player_);
            return;
        }

        new_x = next_x;
        new_y = next_y;

        robot_positions[robot_index].set_new_position(new_x, new_y);

        auto status = level_.get_changing_field().take_status(new_x, new_y);
        if(status){
            robots[robot_index].add_status(std::move(status));
        }

        int difficulty = field.get_cell_difficulty(new_x, new_y);

        if(difficulty > movement_points){
            robots[robot_index].set_remain_pass_diff(difficulty - movement_points);
            return;
        }

        movement_points -= difficulty;
    }
}

template<typename LevelProducer>
void Game<LevelProducer>::energy_restore(){
    player_.restore_energy(energy_to_restore_);
    for(std::size_t i = 0; i < level_.get_robots().size(); i++){
        Robot& robot = level_.get_robot_by_ind(i);
        if(robot.get_health() != 0){
            robot.restore_energy(energy_to_restore_);
        }
    }
}

template<typename LevelProducer>
bool Game<LevelProducer>::victory_check() const{
    const std::vector<Robot>& robots = level_.get_robots();

    for(std::size_t i = 0; i < robots.size(); i++){
        if(robots[i].get_team() != player_.get_team()){
            if(robots[i].get_health() != 0){
                return false;
            }
        }
    }

    return true;
}

template<typename LevelProducer>
bool Game<LevelProducer>::defeat_check() const{
    if(player_.get_health() == 0){
        return true;
    }

    return false;
}

template<typename LevelProducer>
void Game<LevelProducer>::game_start(IRenderer& renderer, InputHandler& input, const PauseAction& pause_action){
    if(needs_initial_ability_){
        std::srand(std::time(nullptr));
        choose_start_ability(renderer, input);
        needs_initial_ability_ = false;
    }

    std::vector<Robot>& robots = level_.get_changing_robots();
    while(game_runs_){
        if(victory_check()){
            if(producer_.has_next_level()){
                player_.clear_statuses();
                player_.restore_energy(player_.get_max_energy());
                player_.set_remain_pass_diff(0);
                level_ = producer_.next_level();
                continue;
            }

            renderer.render(get_data());
            renderer.render_victory();
            input.get_user_int_choice();
            return;
        }

        renderer.render(get_data());
        player_moves(renderer, input, pause_action);
        
        if(!game_runs_){
            return;
        }

        if(victory_check()){
            continue;
        }
        
        player_.process_statuses();
        
        for(std::size_t i = 0; i < robots.size(); i++){
            robot_moves(i);
            robots[i].process_statuses();
            if(defeat_check()){
                renderer.render(get_data());
                renderer.render_defeat();
                input.get_user_int_choice();
                return;
            }

            if(victory_check()){
                break;
            }
        }

        if(victory_check()){
            continue;
        }

        if(level_.get_changing_factory().next_turn()){
            spawn_robot();
        }

        energy_restore();
    }
}

template<typename LevelProducer>
const GameField& Game<LevelProducer>::get_field() const{
    return level_.get_field();
}

template<typename LevelProducer>
const Robot& Game<LevelProducer>::get_player() const{
    return player_;
}

template<typename LevelProducer>
const Position& Game<LevelProducer>::get_player_position() const{
    return level_.get_player_position();
}

template<typename LevelProducer>
const std::vector<Robot>& Game<LevelProducer>::get_robots() const{
    return level_.get_robots();
}

template<typename LevelProducer>
const std::vector<Position>& Game<LevelProducer>::get_robot_positions() const{
    return level_.get_robot_positions();
}

template<typename LevelProducer>
const Factory& Game<LevelProducer>::get_factory() const{
    return level_.get_factory();
}

template<typename LevelProducer>
const std::string& Game<LevelProducer>::get_last_msg() const{
    return last_message_;
}

template<typename LevelProducer>
GameViewData Game<LevelProducer>::get_data() const{
    return {
        level_.get_field(),
        player_,
        level_.get_player_position(),
        level_.get_robots(),
        level_.get_robot_positions(),
        last_message_,
        level_.get_factory()
    };
}

template<typename LevelProducer>
const Level& Game<LevelProducer>::get_level() const{
    return level_;
}

template<typename LevelProducer>
const LevelProducer& Game<LevelProducer>::get_producer() const{
    return producer_;
}