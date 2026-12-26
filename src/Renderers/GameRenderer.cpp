#include <iostream>
#include <iomanip>
#include "GameRenderer.h"

GameRenderer::GameRenderer():
    mode_(ViewMode::Normal) {
    }

void GameRenderer::clear_screen() const{
    std::cout << "\033[2J\033[H";
}

void GameRenderer::render_player_stats(const GameViewData& data) const{
    const Robot& player = data.player;
    std::cout << "HP: " << player.get_health() << "/" << player.get_max_health() << "\n";
    std::cout << "Damage: " << player.get_attack() << "\n";
    std::cout << "Speed: " << player.get_speed() << "\n";
    std::cout << "Energy: " << player.get_energy() << "/" << player.get_max_energy() << "\n";
    std::cout << "XP: " << player.get_cur_exp() << "/" << player.get_exp_to_lvlup() << "\n";
    std::cout << "Level: " << player.get_rank() << "\n";
}

void GameRenderer::render_last_msg(const GameViewData& data) const{
    if(not data.last_message.empty()){
        std::cout << "\n\n" << data.last_message << "\n";
    }
}

void GameRenderer::render_victory() const{
    std::cout << 
        "======================================\n"
        "||                                  ||\n"
        "||             VICTORY!             ||\n"
        "||                                  ||\n"
        "======================================\n"
        "\nEnter any number to return to Main Menu: ";
}

void GameRenderer::render_defeat() const{
    std::cout << 
        "======================================\n"
        "||                                  ||\n"
        "||             DEFEAT...            ||\n"
        "||                                  ||\n"
        "======================================\n"
        "\nEnter any number to return to Main Menu: ";
}

void GameRenderer::set_view_mode(ViewMode mode){
    mode_ = mode;
}

ViewMode GameRenderer::get_view_mode() const {
    return mode_;
}

RenderAppearance GameRenderer::cell_appearance(RenderObject object) const{
    switch (object) {
        case RenderObject::Player: return {'P', ""};
        case RenderObject::Ally: return {'A', ""};
        case RenderObject::Enemy: return {'E', mode_ == ViewMode::Enemies ? "\033[31m" : ""};
        case RenderObject::Factory: return {'F', ""};
        case RenderObject::Floor: return {'.', ""};
        case RenderObject::MediumFloor: return {'~', ""};
        case RenderObject::HardFloor: return {'^', ""};
        case RenderObject::StatusCell: return {'1', "\033[33m"};
        case RenderObject::DoubleStatusCell: return {'2', "\033[35m"};
        case RenderObject::Wall: return {'#', mode_ == ViewMode::Impassable ? "\033[34m" : ""};
    }
    return {'?', ""};
}

void GameRenderer::render_field(const GameViewData& data) const{
    const GameField& field = data.field;
    const Robot& player = data.player;
    const Position& player_position = data.player_position;
    const std::vector<Robot>& robots = data.robots;
    const std::vector<Position>& robot_positions = data.robot_positions;
    const Factory& factory = data.factory;

    std::cout << "    ";
    for(int x = 0; x < field.get_width(); ++x){
        std::cout << std::setw(3) << x;
    }
    std::cout << '\n';

    for(int y = 0; y < field.get_height(); ++y){
        std::cout << std::setw(3) << y << ' ';
        for(int x = 0; x < field.get_width(); ++x){
            RenderObject object = RenderObject::Floor;
            if(!field.check_passable(x, y)){
                object = RenderObject::Wall;
            } else if(field.get_cell_difficulty(x, y) == 2){
                object = RenderObject::MediumFloor;
            } else if(field.get_cell_difficulty(x, y) >= 3){
                object = RenderObject::HardFloor;
            }

            if(factory.occupies(x, y)) object = RenderObject::Factory;
            if(x == player_position.get_x() && y == player_position.get_y()){
                object = RenderObject::Player;
            }

            for(std::size_t i = 0; i < robots.size(); ++i){
                if(robots[i].get_health() != 0 && x == robot_positions[i].get_x() && y == robot_positions[i].get_y()){
                    object = player.get_team() == robots[i].get_team()
                        ? RenderObject::Ally : RenderObject::Enemy;
                    break;
                }
            }

            if(mode_ == ViewMode::Statuses){
                std::size_t count = field.cell_has_status(x, y);
                if (count == 1) object = RenderObject::StatusCell;
                else if (count >= 2) object = RenderObject::DoubleStatusCell;
            }

            RenderAppearance appearance = cell_appearance(object);
            if(!appearance.color.empty()){
                std::cout << appearance.color;
            }
            std::cout << std::setw(3) << appearance.symbol;
            if(!appearance.color.empty()){
                std::cout << "\033[0m";
            }
        }
        std::cout << '\n';
    }
}

void GameRenderer::render_main_menu() const{
    clear_screen();
    std::cout << "★·.·´¯`·.·★ MAIN MENU ★·.·´¯`·.·★\n\n";
    std::cout << "          1 - New Game\n";
    std::cout << "          2 - Load Game\n";
    std::cout << "          3 - Quit\n";
}

void GameRenderer::render_new_game_options() const{
    clear_screen();
    std::cout << "★·.·´¯`·.·★ SELECT GAME MODE ★·.·´¯`·.·★\n\n";
    std::cout << "         1 - Finite Levels\n";
    std::cout << "         2 - Infinite Levels\n";
    std::cout << "         3 - File Levels\n";
}

void GameRenderer::render_pause_menu(const GameViewData& data) const{
    clear_screen();
    render_field(data);
    std::cout << "\n\n      PAUSED      ";
    render_last_msg(data);
}

void GameRenderer::render(const GameViewData& data) const{
    clear_screen();
    render_field(data);
    render_player_stats(data);
    render_last_msg(data);
}

void GameRenderer::render_error(const std::string& msg) const{
    std::cerr << "Error: " << msg << "\n";
}

void GameRenderer::render_config_warn() const{
    std::cout << "\nWarning: Invalid custom binds. Default config is used.\n";
}