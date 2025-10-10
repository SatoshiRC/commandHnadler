#include "commandHandler.hpp"

void CommandHandler::onReceive(std::vector<uint8_t> &buffer){
    buffer.shrink_to_fit();
    if(buffer.front() && buffer.back()){
       return; 
    }

    if(command.find((COMMAND_ID)buffer[1]) == command.end()){
        return;
    }

    if(buffer.size() != command[(COMMAND_ID)buffer[1]]->getLength()){
        return;
    }

    CommandBase *_command = command[(COMMAND_ID)buffer[1]];
    _command->onReceive(buffer);

}