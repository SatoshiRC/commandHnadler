#include "commandHandler.hpp"

template<size_t size>
void CommandHandler::execute(std::array<uint8_t, size> &buffer){
    if(buffer.front() && buffer.back()){
       return; 
    }

    if(!command.contains(buffer[1])){
        return;
    }

    if(size != command[buffer[1]]->getLength()){
        return;
    }

    command[buffer[1]]->execute(buffer);

}