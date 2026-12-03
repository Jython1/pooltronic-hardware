#include "controllers/pump_controller.h"
#include "config.h"
#include <string.h>
#include <stdlib.h>

PumpController::PumpController(Schedule* schedule, TemperatureController* temperController)
    : _schedule(schedule),
      _temperatureController(temperController),
      _relay(PIN_PUMP_REG, PIN_PUMP_PORT, PIN_PUMP_BIT, PIN_PUMP_INV),
      _heaterRelay(PIN_THERMOSTAT_REG, PIN_THERMOSTAT_PORT, PIN_THERMOSTAT_BIT, PIN_THERMOSTAT_INV),
      _enabled(true),
      _isPriorityActive(false), // Изначально ничего не активно
      _priority(TIMER),
      _currentHour(0),
      _lastState(false),
      _heatState(false) {
}

void PumpController::begin() {
    _relay.begin();
    _relay.off();
    _heaterRelay.begin();
    _heaterRelay.off();
}

void PumpController::setEnabled(bool on) {
    _enabled = on;
}

void PumpController::setPriority(Priority p) {
    _priority = p;
    _heatState = false;
}

PumpController::Priority PumpController::getPriority() const {
    return _priority;
}

void PumpController::setCurrentHour(uint8_t hour) {
    _currentHour = hour;
}

void PumpController::update() {
    _updateHardware();
}

void PumpController::_updateHardware() {
    bool shouldRun = shouldPumpRun();

    if (shouldRun != _lastState) {
        _lastState = shouldRun;
        if (shouldRun) _relay.on();
        else _relay.off();
    }

    if (shouldRun && isHeatingNeeded()) {
        _heaterRelay.on();
    } else {
        _heaterRelay.off();
    }
}

bool PumpController::isHeatingNeeded() const {
    if (_temperatureController == nullptr) return false;
    float current = _temperatureController->getTemperature();
    float target  = _temperatureController->getTargetTemperature();

    if (_heatState) {
        if (current >= target + 0.5f) {
            const_cast<PumpController*>(this)->_heatState = false;
            return false;
        }
        return true;
    } else {
        if (current < target - 0.5f) {
            const_cast<PumpController*>(this)->_heatState = true;
            return true;
        }
        return false;
    }
}

bool PumpController::shouldPumpRun() const {
    if (!_enabled) return false;
    
    // Если ни один приоритет не активирован, насос не работает
    if (!_isPriorityActive) return false; 

    if (_priority == TEMPERATURE) {
        return isHeatingNeeded();
    }
    
    if (_priority == FLOW) {
        return true; // Заглушка для датчика потока
    }

    // Для таймера: проверяем, активен ли текущий час
    return _schedule->isHourActive(_currentHour);
}

// =====================================================
//   Обработка команд от Nextion
// =====================================================

bool PumpController::processCommand(const char* cmd) {
    // 1. СОХРАНЕНИЕ МАСКИ ТАЙМЕРА (Просто запоминаем, ничего не включаем)
    if (strncmp(cmd, "PUMP_MASK=", 10) == 0) {
        uint32_t mask = strtoul(cmd + 10, NULL, 10);
        _schedule->fromMask(mask); 
        return true; 
    }

    // 2. ОБРАБОТКА ВКЛЮЧЕНИЯ (Активируем приоритет)
    if (strcmp(cmd, "TIMER_ON") == 0) {
        setPriority(TIMER);
        _isPriorityActive = true; // Флаг активности включен
        update();                 // Сразу применяем
        return true;
    }
    
    if (strcmp(cmd, "TEMPER_ON") == 0) {
        setPriority(TEMPERATURE);
        _isPriorityActive = true;
        update();
        return true;
    }
    
    if (strcmp(cmd, "FLOWSENS_ON") == 0) {
        setPriority(FLOW);
        _isPriorityActive = true;
        update();
        return true;
    }

    // 3. ОБРАБОТКА ВЫКЛЮЧЕНИЯ (Отключаем приоритет)
    if (strcmp(cmd, "TIMER_OFF") == 0) {
        if (_priority == TIMER) _isPriorityActive = false; // Отключаем флаг
        update(); // Выключаем насос, если других активных приоритетов нет
        return true;
    }
    
    if (strcmp(cmd, "TEMPER_OFF") == 0) {
        if (_priority == TEMPERATURE) _isPriorityActive = false;
        update();
        return true;
    }
    
    if (strcmp(cmd, "FLOWSENS_OFF") == 0) {
        if (_priority == FLOW) _isPriorityActive = false;
        update();
        return true;
    }

    // 4. ОБЩЕЕ ПРИМЕНЕНИЕ
    if (strcmp(cmd, "PUMP_APPLY") == 0) {
        update();
        return true;
    }

    return false;
}

bool PumpController::isHourActive(uint8_t hour) const {
    return _schedule->isHourActive(hour);
}

uint8_t PumpController::getActiveHours() const {
    uint8_t count = 0;
    for (uint8_t i = 0; i < 24; i++) {
        if (_schedule->isHourActive(i)) count++;
    }
    return count;
}

bool PumpController::isRunningNow() const {
    return shouldPumpRun();
}