#include "controllers/heater_controller.h"
#include "config.h"
#include <string.h>
#include <stdlib.h>

// =====================================================
//   Конструктор
// =====================================================

HeaterController::HeaterController(TemperatureController* temp,
                                   PumpController* pump)
    : _temperatureController(temp),
      _pumpController(pump),
      _relay(PIN_THERMOSTAT_REG, PIN_THERMOSTAT_PORT, PIN_THERMOSTAT_BIT, PIN_THERMOSTAT_INV),
      _enabled(false),
      _pumpRunning(false) {
}

void HeaterController::begin() {
    _relay.begin();
    _relay.off();
}

// =====================================================
//   Логика нагрева
// =====================================================

void HeaterController::update() {
    // 1. Без насоса — не греем
    if (!_pumpRunning) {
        _relay.off();
        return;
    }

    // 2. Выключено пользователем
    if (!_enabled) {
        _relay.off();
        return;
    }

    // 3. Датчик неисправен
    if (!_temperatureController->isSensorValid()) {
        _relay.off();
        return;
    }

    // 4. Цель некорректна
    if (!_temperatureController->isTargetValid()) {
        _relay.off();
        return;
    }

    // 5. Гистерезис 0.5°
    float current = _temperatureController->getTemperature();
    float target  = _temperatureController->getTargetTemperature();

    bool shouldHeat;

    if (_relay.isOn()) {
        // Уже греем — выключаем только если перегрелось
        if (current >= target + 0.5f) {
            shouldHeat = false;
        } else {
            shouldHeat = true;
        }
    } else {
        // Не греем — включаем если температура упала
        if (current < target - 0.5f) {
            shouldHeat = true;
        } else {
            shouldHeat = false;
        }
    }

    if (shouldHeat) _relay.on();
    else _relay.off();
}

// =====================================================
//   Обработка команд от Nextion
// =====================================================

bool HeaterController::processCommand(const char* cmd) {
    // --- HEAT_ON= — 8 символов + 4 байта ---
    if (strncmp(cmd, "HEAT_ON", 7) == 0) {
        _enabled = true;
        return true;
    }

    if (strncmp(cmd, "HEAT_OFF", 8) == 0) {
    _enabled = false;
    return true;
    }

    if (strcmp(cmd, "HEAT_APPLY") == 0) {
        update();
        return true;
    }

    return false;
}