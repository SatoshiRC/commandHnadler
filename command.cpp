#include "command.hpp"

std::vector<uint8_t> ConnectionCheckCommand::constructBuffer(uint8_t counter){
    std::vector<uint8_t> res(length, 0);
    res[0] = startByte;
    res[1] = (uint8_t)id;
    res[length - 1] = endByte;

    res[2] = 0b01111111&counter;
    
    return res;
}

std::vector<uint8_t> RequestCommand::constructBuffer(COMMAND_ID command){
    std::vector<uint8_t> res(length, 0);
    res[0] = startByte;
    res[1] = (uint8_t)id;
    res[length - 1] = endByte;

    res[2] = (uint8_t)command;

    return res;
}

std::vector<uint8_t> SensorStatusCommand::constructBuffer(bool isErrorOnIMU,
        bool isErrorOnBarometer,
        bool isErrorOnGps,
        bool isErrorOnTof,
        bool isErrorOnCamera){
    std::vector<uint8_t> res(length, 0);
    res[0] = startByte;
    res[1] = (uint8_t)id;
    res[length - 1] = endByte;

    // TODO: Implement sensor status encoding
    
    return res;
}

std::vector<uint8_t> SetGoalCommand::constructBuffer(float latitude, float longitude){
    std::vector<uint8_t> res(length, 0);
    res[0] = startByte;
    res[1] = (uint8_t)id;
    res[length - 1] = endByte;

    // TODO: Implement latitude and longitude encoding
    
    return res;
}

std::vector<uint8_t> AltitudeCommand::constructBuffer(
        uint16_t altitude,
        float pressure,
        float temperature){
    std::vector<uint8_t> res(length, 0);
    res[0] = startByte;
    res[1] = (uint8_t)id;
    res[length - 1] = endByte;

    // TODO: Implement altitude, pressure, temperature encoding
    
    return res;
}

std::vector<uint8_t> SetModeCommand::constructBuffer(){
    std::vector<uint8_t> res(length, 0);
    res[0] = startByte;
    res[1] = (uint8_t)id;
    res[length - 1] = endByte;

    // TODO: Implement mode setting encoding
    
    return res;
}

std::vector<uint8_t> AbsoluteNavigationCommand::constructBuffer(
        float latitude, float longitude,
        int8_t leftMotor, int8_t rightMotor){
    std::vector<uint8_t> res(length, 0);
    res[0] = startByte;
    res[1] = (uint8_t)id;
    res[length - 1] = endByte;

    // TODO: Implement absolute navigation data encoding
    
    return res;
}

std::vector<uint8_t> RelativeNavigationCommand::constructBuffer(
        float latitude, float longitude,
        int8_t leftMotor, int8_t rightMotor,
        bool isDetectedOnCamera, bool isDetectedOnTof,
        uint16_t tofRange,
        int8_t goalDirection){
    std::vector<uint8_t> res(length, 0);
    res[0] = startByte;
    res[1] = (uint8_t)id;
    res[length - 1] = endByte;

    // TODO: Implement relative navigation data encoding
    
    return res;
}

