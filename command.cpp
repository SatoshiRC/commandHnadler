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

std::vector<uint8_t> SensorStatusCommand::constructBuffer(bool isErrorOnTof,
        bool isErrorOnCamera,    
        bool isErrorOnBarometer,
        bool isErrorOnMagnetmeter,
        bool isErrorOnImu,
        bool isErrorOnGps
    ){
    std::vector<uint8_t> res(length, 0);
    res[0] = startByte;
    res[1] = (uint8_t)id;
    res[length - 1] = endByte;

    // TODO: Implement sensor status encoding
    res[2] |= (uint8_t)isErrorOnTof<<5;
    res[2] |= (uint8_t)isErrorOnCamera<<4;
    res[2] |= (uint8_t)isErrorOnBarometer<<3;
    res[2] |= (uint8_t)isErrorOnMagnetmeter<<2;
    res[2] |= (uint8_t)isErrorOnImu<<1;
    res[2] |= (uint8_t)isErrorOnGps; 

    
    return res;
}

std::vector<uint8_t> SetGoalCommand::constructBuffer(float latitude, float longitude){
    std::vector<uint8_t> res(length, 0);
    res[0] = startByte;
    res[1] = (uint8_t)id;
    res[length - 1] = endByte;

    // TODO: Implement latitude and longitude encoding
    uint8_t *pLatitude = (uint8_t*)&latitude;
    res[2] = *pLatitude++;
    res[3] = *pLatitude++;
    res[4] = *pLatitude++;
    res[5] = *pLatitude++;

    uint8_t *pLongitude = (uint8_t*)&longitude;
    res[6] = *pLongitude++;
    res[7] = *pLongitude++;
    res[8] = *pLongitude++;
    res[9] = *pLongitude++;
    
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

    // TODO: Implement altitude, pressure, temperature 
    uint8_t *pAltitude = (uint8_t*)&altitude;
    res[2] = *pAltitude++;
    res[3] = *pAltitude;

    uint8_t *pPressure = (uint8_t*)&pressure;
    res[4] = *pPressure++;
    res[5] = *pPressure++;
    res[6] = *pPressure++;
    res[7] = *pPressure++;

    uint8_t *pTemperature = (uint8_t*)&temperature;
    res[8] = *pTemperature++;
    res[9] = *pTemperature++;
    res[10] = *pTemperature++;
    res[11] = *pTemperature++;
    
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
    uint8_t *pLatitude = (uint8_t*)&latitude;
    res[2] = *pLatitude++;
    res[3] = *pLatitude++;
    res[4] = *pLatitude++;
    res[5] = *pLatitude++;

    uint8_t *pLongitude = (uint8_t*)&longitude;
    res[6] = *pLongitude++;
    res[7] = *pLongitude++;
    res[8] = *pLongitude++;
    res[9] = *pLongitude++;

    res[10] = *(uint8_t*)&leftMotor;
    res[11] = *(uint8_t*)&rightMotor;
    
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
    uint8_t *pLatitude = (uint8_t*)&latitude;
    res[2] = *pLatitude++;
    res[3] = *pLatitude++;
    res[4] = *pLatitude++;
    res[5] = *pLatitude++;

    uint8_t *pLongitude = (uint8_t*)&longitude;
    res[6] = *pLongitude++;
    res[7] = *pLongitude++;
    res[8] = *pLongitude++;
    res[9] = *pLongitude++;

    res[10] = *(uint8_t*)&leftMotor;
    res[11] = *(uint8_t*)&rightMotor;
    
    res[12] |= (uint8_t)isDetectedOnCamera<<7;
    res[12] |= (uint8_t)isDetectedOnTof<<6;
    res[12] |= (tofRange>>8)&0b1111;
    res[13] = (tofRange&0xff);
    res[14] = *(uint8_t*)&goalDirection;

    return res;
}

