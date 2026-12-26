#ifndef I_STATUS_H
#define I_STATUS_H

#include <string>
#include <memory>
class Robot;

class IStatus{
    public:
        virtual std::string get_name() const = 0;
        virtual bool blocks_movement() = 0;
        virtual bool blocks_ability() = 0;
        virtual int process_damage(int damage) = 0;
        virtual void process_turn(Robot& robot) = 0;
        virtual bool is_finished() const = 0;
        virtual std::unique_ptr<IStatus> clone() const = 0;
        virtual void merge(const IStatus& other) = 0; 
        virtual int get_state_value() const = 0;

        virtual ~IStatus() = default;
};

#endif