#include "controllers/ph_controller.h"
#include "config.h"
#include <string.h>
#include <stdlib.h>

PhController::PhController()
    : _relay(PIN_PH_MINUS_REG, PIN_PH_MINUS_PORT, PIN_PH_MINUS_BIT, PIN_PH_MINUS_INV),
      _ph(7.0f),
      _targetPh(7.0f),
      _enabled(false),
      _dosing(false),
      _dosesLeft(600),
      _sensorDays(0),
      _daysToCalib(90) {
}

void PhController::begin() {
    _relay.begin();
    _relay.off();
}

void PhController::update() {
    // Заглушка датчика pH — 7.0
    // TODO: чтение ADC

    // Логика дозатора
    if (!_enabled) {
        _dosing = false;
        _relay.off();
        return;
    }

    bool need = shouldDose();

    if (need != _dosing) {
        _dosing = need;
        if (need) {
            _relay.on();
            if (_dosesLeft > 0) _dosesLeft--;
        } else {
            _relay.off();
        }
    }
}

bool PhController::shouldDose() const {
    // Дозировать, если текущий pH выше цели на 0.2
    return _ph > (_targetPh + 0.2f);
}

bool PhController::processCommand(const char* cmd) {
    // --- GET_PH_PAGE ---
    if (strcmp(cmd, "GET_PH_PAGE") == 0) {
        return true;
    }

    // --- SET_PH_ON=1 / 0 ---
    if (strncmp(cmd, "SET_PH_ON=", 10) == 0) {
        _enabled = (atoi(cmd + 10) == 1);
        return true;
    }

    // --- SET_PH_TARGET=7.0 ---
    if (strncmp(cmd, "SET_PH_TARGET=", 14) == 0) {
        _targetPh = atof(cmd + 14);
        return true;
    }

    // --- PH_APPLY ---
    if (strcmp(cmd, "PH_APPLY") == 0) {
        update();
        return true;
    }

    return false;
}