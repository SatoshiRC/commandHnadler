#ifndef _INC_COMMAND_HPP_
#define _INC_COMMAND_HPP_

#include <array>
#include <vector>
#include "commandHandler.hpp"

struct CommandBase{
    CommandBase(uint8_t length):length(length+3){}
    ~CommandBase(){};
    uint8_t getLength(){return length;}
    virtual void onReceive(std::vector<uint8_t> &rawBuffer) = 0;
    virtual std::vector<uint8_t> constructBuffer() = 0;
protected:
    const uint8_t length;
private:
};

struct ConnectionCheckCommand:public CommandBase{
    ConnectionCheckCommand():CommandBase(1){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer();
private:
    bool isConnected;

};

struct SensorStatusCommand:public CommandBase{
    SensorStatusCommand():CommandBase(1){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer();
};

struct RequestCommand:public CommandBase{
    RequestCommand():CommandBase(1){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer();
};


struct SetGoalCommand:public CommandBase{
    SetGoalCommand():CommandBase(8){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer();
};


struct AltitudeCommand:public CommandBase{
    AltitudeCommand():CommandBase(8){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer();
};


struct AbsoluteNavigationCommand:public CommandBase{
    AbsoluteNavigationCommand():CommandBase(10){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer();
};


struct RelativeNavigationCommand:public CommandBase{
    RelativeNavigationCommand():CommandBase(10){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer();
};

#endif //_INC_COMMAND_HPP_