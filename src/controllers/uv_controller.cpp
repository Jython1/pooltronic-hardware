#include "controllers/uv_controller.h"
#include "config.h"
#include <string.h>
#include <stdlib.h>

UvController::UvController()
    : _relay(PIN_UV_REG, PIN_UV_PORT, PIN_UV_BIT, PIN_UV_INV),
      _enabled(false),
      _hoursLeft(8000),
      _maxHours(8000) {
}

void UvController::begin() {
    _relay.begin();
    _relay.off();
}

void UvController::update() {
    // Реле по флагу
    if (_enabled) _relay.on();
    else _relay.off();

    // TODO: учёт ресурса — уменьшать _hoursLeft раз в час
}

bool UvController::processCommand(const char* cmd) {
    // --- GET_UV_PAGE ---
    if (strcmp(cmd, "GET_UV_PAGE") == 0) {
        return true;   // отправку делает UvView
    }

    // --- SET_UV_ON=1 / SET_UV_ON=0 ---
    if (strncmp(cmd, "SET_UV_ON=", 10) == 0) {
        _enabled = (atoi(cmd + 10) == 1);
        return true;
    }

    // --- UV_APPLY ---
    if (strcmp(cmd, "UV_APPLY") == 0) {
        update();
        return true;
    }

    return false;
}