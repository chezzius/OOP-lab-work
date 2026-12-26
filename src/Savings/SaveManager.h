#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include <iosfwd>
#include <vector>
#include <memory>
#include <string>
#include "../Statuses/IStatus.h"

class Robot;
class IAbility;
class GameField;
class Factory;
class Level;
class SavedGame;

class SaveManager{
    private:
        void write_robot_statuses(std::ostream& out, const Robot& robot);
        std::vector<std::unique_ptr<IStatus>> read_statuses(std::istream& in, int max_count);
        std::unique_ptr<IAbility> read_ability(std::istream& in);
        
    public:
        void write_status(std::ostream& out, const IStatus& status);
        std::unique_ptr<IStatus> read_status(std::istream& in);
        void write_robot(std::ostream& out, const Robot& robot);
        Robot read_robot(std::istream& in);
        void write_field(std::ostream& out, const GameField& field);
        GameField read_field(std::istream& in);
        void write_factory(std::ostream& out, const Factory& factory);
        Factory read_factory(std::istream& in, const GameField& field);
        void write_level(std::ostream& out, const Level& level);
        Level read_level(std::istream& in);
        void save(const std::string& path, const SavedGame& game);
        SavedGame load(const std::string& path);
};

#endif