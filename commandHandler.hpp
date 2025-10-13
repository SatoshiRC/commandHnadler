#ifndef _INC_COMMAND_HANDLER_HPP_
#define _INC_COMMAND_HANDLER_HPP_

#include <map>
#include <string>
#include <array>

#include "command.hpp"

struct CommandHandler{
    CommandHandler();

    inline void registerCommand(CommandBase *command){
        COMMAND_ID id = command->getCommandId();
        this->command[id] = command;
    }

    void onReceive(std::vector<uint8_t> &buffer);

private:
    std::map<COMMAND_ID, CommandBase*> command;
};

#endif //_INC_COMMAND_HANDLER_HPP_