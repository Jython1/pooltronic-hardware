#include "controllers/rx_controller.h"
#include "config.h"
#include <string.h>
#include <stdlib.h>

RxController::RxController()
    : _rx(777),
      _targetRx(777),
      _enabled(false),
      _sensorDays(0),
      _daysToCalib(90) {
}

void RxController::begin() {
    // TODO: инициализация ADC
}

void RxController::update() {
    // Заглушка датчика Rx — 777
    // TODO: чтение ADC
}

bool RxController::processCommand(const char* cmd) {
    // --- GET_RX_PAGE ---
    if (strcmp(cmd, "GET_RX_PAGE") == 0) {
        return true;
    }

    // --- SET_RX_ON=1 / 0 ---
    if (strncmp(cmd, "SET_RX_ON=", 10) == 0) {
        _enabled = (atoi(cmd + 10) == 1);
        return true;
    }

    // --- SET_RX_TARGET=777 ---
    if (strncmp(cmd, "SET_RX_TARGET=", 14) == 0) {
        _targetRx = atoi(cmd + 14);
        return true;
    }

    // --- RX_APPLY ---
    if (strcmp(cmd, "RX_APPLY") == 0) {
        update();
        return true;
    }

    return false;
}