#ifndef TEMPER_CONTROLLER_H
#define TEMPER_CONTROLLER_H

#include <Arduino.h>
#include "services/icommand_handler.h"

class TemperatureController : public ICommandHandler {
public:
    void begin();
    void update();

    float getTemperature() const { return _temperature; }
    bool isSensorValid() const;

    float getTargetTemperature() const { return _targetTemperature; }
    void setTargetTemperature(float val) { _targetTemperature = val; }
    bool isTargetValid() const;

    bool isFreezeWarningOn() const { return _isFreezeWarning; }
    void setFreezeWarning(bool on) { _isFreezeWarning = on; }
    bool isFrostAlarm() const;

    bool processCommand(const char* cmd) override;

private:
    float _temperature = 0.0f;
    float _targetTemperature = 24.0f;
    bool  _isFreezeWarning = false;
    float _frostThreshold = 5.0f;

    // Для аналогового перебора
    uint8_t _adcPin = 0;
    unsigned long _lastCheck = 0;
    uint8_t _foundPin = 255;   // 255 = не найден
};

#endif