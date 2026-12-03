#include "controllers/temper_controller.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include <string.h>
#include <stdlib.h>

// На схеме: TEMP-2 подключен к PA3 (пин 25 в Arduino)
#define ONE_WIRE_PIN  24  

OneWire _oneWire(ONE_WIRE_PIN);
DallasTemperature _sensors(&_oneWire);

void TemperatureController::begin() {
    _sensors.begin();
}

void TemperatureController::update() {
    _sensors.requestTemperatures();
    float t = _sensors.getTempCByIndex(0);

    _temperature = t;

    /*
    if (t > -50.0f && t < 80.0f) {
        _temperature = t;
    }*/
}

bool TemperatureController::isSensorValid() const {
    return (_temperature > -10.0f && _temperature < 50.0f);
}

bool TemperatureController::isTargetValid() const {
    return (_targetTemperature >= 10.0f && _targetTemperature <= 40.0f);
}

bool TemperatureController::isFrostAlarm() const {
    if (!_isFreezeWarning) return false;
    return _temperature < _frostThreshold;
}

bool TemperatureController::processCommand(const char* cmd) {
    if (strncmp(cmd, "TARGET_TEMPER=", 14) == 0) {
        _targetTemperature = atof(cmd + 14);
        return true;
    }
    if (strncmp(cmd, "WARN_ABOUT_FREEZE=", 18) == 0) {
        _isFreezeWarning = (atoi(cmd + 18) == 1);
        return true;
    }
    return false;
}