#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <iomanip>
#include <limits>
#include <utility>
#include <filesystem>
#include <fstream>
#include "SaveManager.h"
#include "../Robot.h"
#include "../Statuses/Burning.h"
#include "../Statuses/Overload.h"
#include "../Statuses/Shield.h"
#include "../Statuses/Slow.h"
#include "../Abilities/Healing.h"
#include "../Abilities/HitAround.h"
#include "../Abilities/LongDistanceHit.h"
#include "../Abilities/Teleportation.h"
#include "../GameField.h"
#include "../Factory.h"
#include "../Levels/Level.h"
#include "SavedGame.h"

void SaveManager::write_status(std::ostream& out, const IStatus& status){
    out << status.get_name() << ' ' << status.get_state_value() << '\n';
}

void SaveManager::write_robot_statuses(std::ostream& out, const Robot& robot){
    out << robot.get_statuses_count() << '\n';

    for (std::size_t i = 0; i < robot.get_statuses_count(); ++i){
        write_status(out, robot.get_status(i));
    }
}

std::unique_ptr<IStatus> SaveManager::read_status(std::istream& in){
    std::string name;
    int value;

    if (!(in >> name >> value) || value < 0){
        throw std::runtime_error("Invalid status record");
    }

    if (name == "Slow"){
        return std::make_unique<Slow>(value);
    }
    if (name == "Shield"){
        return std::make_unique<Shield>(value);
    }
    if (name == "Burning" && value > 0){
        return std::make_unique<Burning>(value);
    }
    if (name == "Overload" && value <= 1){
        return std::make_unique<Overload>(value == 1);
    }

    throw std::runtime_error("Invalid status type or value");
}

std::vector<std::unique_ptr<IStatus>> SaveManager::read_statuses(std::istream& in, int max_count){
    int count;
    if (!(in >> count) || count < 0 || count > max_count){
        throw std::runtime_error("Invalid status count");
    }

    std::vector<std::unique_ptr<IStatus>> statuses;
    for (int i = 0; i < count; ++i){
        statuses.push_back(read_status(in));
    }

    return statuses;
}

std::unique_ptr<IAbility> SaveManager::read_ability(std::istream& in){
    std::string name;
    int upgrades;
    if(!(in >> std::quoted(name) >> upgrades) || upgrades < 0){
        throw std::runtime_error("Invalid ability record");
    }

    std::unique_ptr<IAbility> ability;
    int max_upgrades = 27;

    if(name == "Healing"){
        ability = std::make_unique<Healing>();
    }else if(name == "Hit Around"){
        ability = std::make_unique<HitAround>();
    }else if(name == "Long Distance Hit"){
        ability = std::make_unique<LongDistanceHit>();
    }else if(name == "Teleportation"){
        ability = std::make_unique<Teleportation>();
    }else{
        throw std::runtime_error("Unknown ability: " + name);
    }

    if(upgrades > max_upgrades){
        throw std::runtime_error("Invalid upgrade count");
    }

    for(int i = 0; i < upgrades; ++i){
        ability->upgrade();
    }
    return ability;
}

void SaveManager::write_robot(std::ostream& out, const Robot& robot){
    out << robot.get_max_health() << ' ' << robot.get_max_energy() << ' '
        << robot.get_attack() << ' ' << robot.get_speed() << ' '
        << robot.get_exp_to_lvlup() << ' ' << robot.get_team() << '\n';
    out << robot.get_health() << ' ' << robot.get_energy() << ' '
        << robot.get_cur_exp() << ' ' << robot.get_rank() << ' '
        << robot.get_remain_pass_diff() << '\n';

    out << robot.get_abilities_count() << '\n';
    for(std::size_t i = 0; i < robot.get_abilities_count(); ++i){
        const IAbility& ability = robot.get_ability(i);
        out << std::quoted(ability.get_name()) << ' ' << ability.get_upgrade_level() << '\n';
    }

    write_robot_statuses(out, robot);
}

Robot SaveManager::read_robot(std::istream& in){
    int max_health, max_energy, attack, speed, exp_to_lvlup, team;
    int health, energy, exp, rank, remain_pass_diff;

    if(!(in >> max_health >> max_energy >> attack >> speed >> exp_to_lvlup >> team >> health >> energy >> exp >> rank >> remain_pass_diff)){
        throw std::runtime_error("Incomplete robot record");
    }

    if(health < 0 || health > max_health || energy < 0 || energy > max_energy ||
        exp < 0 || exp >= exp_to_lvlup || rank < 1 ||
        rank > std::numeric_limits<int>::digits || remain_pass_diff < 0){
        throw std::runtime_error("Invalid robot state");
    }

    Robot robot(max_health, max_energy, attack, speed, exp_to_lvlup, team);
    robot.health_ = health;
    robot.energy_ = energy;
    robot.cur_exp_ = exp;
    robot.rank_ = rank;
    robot.set_remain_pass_diff(remain_pass_diff);

    int ability_count;
    if(!(in >> ability_count) || ability_count < 0 || ability_count > 4){
        throw std::runtime_error("Invalid ability count");
    }

    for(int i = 0; i < ability_count; ++i){
        auto ability = read_ability(in);
        if(robot.has_ability(ability->get_name())){
            throw std::runtime_error("Duplicate robot ability");
        }
        robot.add_ability(std::move(ability));
    }

    for(auto& status : read_statuses(in, 4)){
        if(robot.has_status(status->get_name())){
            throw std::runtime_error("Duplicate robot status");
        }
        robot.add_status(std::move(status));
    }

    return robot;
}

void SaveManager::write_field(std::ostream& out, const GameField& field){
    out << field.get_height() << ' ' << field.get_width() << '\n';

    for(const auto& row : field.field_){
        for(const Cell& cell : row){
            out << (cell.can_pass() ? 1 : 0) << ' ' << cell.get_difficulty_of_passing() << ' ' << cell.get_statuses_count() << '\n';

            for(std::size_t i = 0; i < cell.get_statuses_count(); ++i){
                write_status(out, cell.get_status(i));
            }
        }
    }
}

GameField SaveManager::read_field(std::istream& in){
    int height, width;
    if(!(in >> height >> width) ||
       height < GameField::min_height_ || height > GameField::max_height_ ||
       width < GameField::min_width_ || width > GameField::max_width_){
        throw std::runtime_error("Invalid field dimensions");
    }

    std::vector<std::vector<Cell>> cells(height);
    for(auto& row : cells){
        for(int x = 0; x < width; ++x){
            int passable, difficulty;
            if(!(in >> passable >> difficulty) ||
               (passable != 0 && passable != 1) || difficulty <= 0){
                throw std::runtime_error("Invalid cell");
            }

            auto statuses = read_statuses(in, 2);
            row.emplace_back(passable == 1, difficulty, std::move(statuses));
        }
    }

    return GameField(height, width, std::move(cells));
}

void SaveManager::write_factory(std::ostream& out, const Factory& factory){
    out << factory.get_x() << ' ' << factory.get_y() << ' ' << factory.spawn_interval_ << ' ' << factory.turns_passed_ << ' ' << factory.robot_rank_ << '\n';
}

Factory SaveManager::read_factory(std::istream& in, const GameField& field){
    int x, y, interval, turns, rank;
    if(!(in >> x >> y >> interval >> turns >> rank)){
        throw std::runtime_error("Incomplete factory record");
    }

    if(x < 0 || x >= field.get_width() - 1 ||
       y < 0 || y >= field.get_height() - 1 ||
       interval <= 0 || turns < 0 || turns >= interval ||
       rank < 1 || rank > Factory::max_robot_rank){
        throw std::runtime_error("Invalid factory state");
    }

    Factory factory(x, y, interval, rank);
    factory.turns_passed_ = turns;
    return factory;
}

void SaveManager::write_level(std::ostream& out, const Level& level){
    write_field(out, level.get_field());
    write_factory(out, level.get_factory());

    const Position& player = level.get_player_position();
    out << player.get_x() << ' ' << player.get_y() << '\n';

    const auto& robots = level.get_robots();
    const auto& positions = level.get_robot_positions();
    if(robots.size() != positions.size()){
        throw std::runtime_error("Robot and position counts differ");
    }

    out << robots.size() << '\n';
    for(std::size_t i = 0; i < robots.size(); ++i){
        out << positions[i].get_x() << ' ' << positions[i].get_y() << '\n';
        write_robot(out, robots[i]);
    }
}

Level SaveManager::read_level(std::istream& in){
    GameField field = read_field(in);
    Factory factory = read_factory(in, field);

    int player_x, player_y, robot_count;
    if(!(in >> player_x >> player_y >> robot_count) || robot_count < 0){
        throw std::runtime_error("Invalid level header");
    }

    std::vector<Robot> robots;
    std::vector<Position> positions;
    for(int i = 0; i < robot_count; ++i){
        int x, y;
        if(!(in >> x >> y)){
            throw std::runtime_error("Incomplete robot position");
        }

        robots.push_back(read_robot(in));
        positions.emplace_back(x, y);
    }

    return Level(std::move(field), Position(player_x, player_y),
                 std::move(robots), std::move(positions), factory);
}

void SaveManager::save(const std::string& path, const SavedGame& game){
    const std::filesystem::path temporary = path + ".tmp";
    try{
        std::ofstream out(temporary);
        if(!out){
            throw std::runtime_error("Cannot open temporary save file");
        }

        out << "ROBOT_SAVE 1\n";
        out << static_cast<int>(game.get_mode()) << ' ' << game.get_current_level() << '\n';
        write_robot(out, game.get_player());
        write_level(out, game.get_level());

        if(game.get_mode() == GameMode::File){
            out << game.get_remaining_levels().size() << '\n';
            for(const Level& level : game.get_remaining_levels()){
                write_level(out, level);
            }
        }

        out.close();
        if(!out){
            throw std::runtime_error("Cannot finish writing save file");
        }

        std::filesystem::rename(temporary, path);
    }catch(...){
        std::error_code error;
        std::filesystem::remove(temporary, error);
        throw;
    }
}

SavedGame SaveManager::load(const std::string& path){
    std::ifstream in(path);
    if(!in){
        throw std::runtime_error("Cannot open save file");
    }

    std::string signature;
    int version;
    if(!(in >> signature >> version) || signature != "ROBOT_SAVE" || version != 1){
        throw std::runtime_error("Unknown save format");
    }

    int mode, current_level;
    if(!(in >> mode >> current_level) || mode < 1 || mode > 3 || current_level < 1){
        throw std::runtime_error("Invalid game mode or level number");
    }

    GameMode game_mode = static_cast<GameMode>(mode);
    Robot player = read_robot(in);
    Level level = read_level(in);
    std::vector<Level> remaining_levels;

    if(game_mode == GameMode::File){
        int count;
        if(!(in >> count) || count < 0){
            throw std::runtime_error("Invalid remaining level count");
        }

        for(int i = 0; i < count; ++i){
            remaining_levels.push_back(read_level(in));
        }
    }

    in >> std::ws;
    if(in.bad() || !in.eof()){
        throw std::runtime_error("Unexpected data at end of save");
    }

    return {game_mode, current_level, std::move(player), std::move(level), std::move(remaining_levels)};
}