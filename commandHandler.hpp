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

    inline void registerCommand(CommandBase *command){
        this->command[command->getCommandId()] = command;
    }

    void onReceive(std::vector<uint8_t> &buffer);

private:
    std::map<COMMAND_ID, CommandBase*> command;
};

#endif //_INC_COMMAND_HANDLER_HPP_