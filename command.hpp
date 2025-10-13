#ifndef _INC_COMMAND_HPP_
#define _INC_COMMAND_HPP_

/* Canstで使用するコマンドの実装
 * アプリケーションで受信したコマンドはcommandHandlerのonReceive()か各コマンドのonReceive()を呼び出す．
 * 受信イベントの処理は地上系と機体で異なるのでアプリケーションごとに実装する．
 * コマンドを送信するときはconstructBuffer()関数で生成したフレームをアプリケーション側で送信する．
*/

#include <array>
#include <vector>
#include <functional>
#include <cstdint>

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

struct CommandBase{
    CommandBase(COMMAND_ID id, uint8_t length):id(id), length(length+3){}
    ~CommandBase(){};
    uint8_t getLength(){return length;}
    COMMAND_ID getCommandId(){return id;}
    virtual void onReceive(std::vector<uint8_t> &rawBuffer) = 0;
    std::vector<uint8_t> constructBuffer(){std::vector<uint8_t> res; return res;}
protected:
    const COMMAND_ID id;
    const uint8_t length;
    std::function<void(void)> onReceiveCallback;

    const uint8_t startByte = 's';
    const uint8_t endByte = 'e';
};

struct ConnectionCheckCommand:public CommandBase{
    ConnectionCheckCommand():CommandBase(COMMAND_ID::CONNACTION_CHACK, 1){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer(uint8_t counter);
private:
    bool isConnected;

};

struct SensorStatusCommand:public CommandBase{
    SensorStatusCommand():CommandBase(COMMAND_ID::SENSOR_STATUS, 1){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer(
        bool isErrorOnTof,
        bool isErrorOnCamera,    
        bool isErrorOnBarometer,
        bool isErrorOnMagnetmeter,
        bool isErrorOnImu,
        bool isErrorOnGps);
private:
    bool isErrorOnTof;
    bool isErrorOnCamera;
    bool isErrorOnBarometer;
    bool isErrorOnMagnetmeter;
    bool isErrorOnImu;
    bool isErrorOnGps;
};

struct RequestCommand:public CommandBase{
    RequestCommand():CommandBase(COMMAND_ID::REQUEST,1){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer(COMMAND_ID command);
};


struct SetGoalCommand:public CommandBase{
    SetGoalCommand():CommandBase(COMMAND_ID::SET_GOAL,8){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer(float latitude, float longitude);
private:
    float latitude;
    float longitude;
};


struct AltitudeCommand:public CommandBase{
    AltitudeCommand():CommandBase(COMMAND_ID::ALTITUDE, 10){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer(
        uint16_t altitude,
        float pressure,
        float temperature);
private:
    uint16_t altitude;
    float pressure;
    float temperature;
};

struct SetModeCommand:public CommandBase{
    SetModeCommand():CommandBase(COMMAND_ID::SET_MODE ,12){}
    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer();
private:

};


struct AbsoluteNavigationCommand:public CommandBase{
    AbsoluteNavigationCommand():CommandBase(COMMAND_ID::ABSOLUTE_NAVIGATION, 10){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer(
        float latitude, float longitude,
        int8_t leftMotor, int8_t rightMotor
    );
private:
    float latitude;
    float longitude;
    int8_t leftMotor;
    int8_t rightMotor;
};


struct RelativeNavigationCommand:public CommandBase{
    RelativeNavigationCommand():CommandBase(COMMAND_ID::RELATIVE_NAVIGATION, 10){}

    void onReceive(std::vector<uint8_t> &rawBuffer);
    std::vector<uint8_t> constructBuffer(
        float latitude, float longitude,
        int8_t leftMotor, int8_t rightMotor,
        bool isDetectedOnCamera, bool isDetectedOnTof,
        uint16_t tofRange,
        int8_t goalDirection
    );
private:
    float latitude;
    float longitude;
    int8_t leftMotor;
    int8_t rightMotor;
    bool isDetectedOnCamera;
    bool isDetectedOnTof;
    uint16_t tofRange;
    int8_t goalDirection;
};

#endif //_INC_COMMAND_HP_