#ifndef _INC_COMMAND_HANDLER_HPP_
#define _INC_COMMAND_HANDLER_HPP_

#include <map>
#include <string>
#include <array>

#include "command.hpp"

enum class COMMAND_ID{
    CONNACTION_CHACK = 0,
    SENSOR_STATUS,
    REQUEST,
    SET_GOAL,
    ALTITUDE,
    SET_MODE,
    ABSOLUTE_NAVIGATION,
    RELATIVE_NAVIGATION,
};

struct CommandHandler{
    CommandHandler();

    inline void registerCommand(COMMAND_ID id, CommandBase *command){
        this->command[id] = command;
    }

    template<size_t size>
    void execute(std::array<uint8_t, size> &buffer);

private:
    std::map<COMMAND_ID, CommandBase*> command;
};

#endif //_INC_COMMAND_HANDLER_HPP_