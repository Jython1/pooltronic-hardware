#include "controllers/hydro_controller.h"
#include "config.h"
#include <string.h>
#include <stdlib.h>

// =====================================================
//   Конструктор
// =====================================================

HydroController::HydroController(PumpController* pump)
    : _relay(PIN_HYDROLYSIS_REG, PIN_HYDROLYSIS_PORT, PIN_HYDROLYSIS_BIT, PIN_HYDROLYSIS_INV),
      _pumpController(pump),
      _enabled(false),
      _minutesPerHour(60),
      _workingNow(false),
      _hoursWorked(0),
      _hoursLeft(5000),
      _hoursToClean(500),
      _hoursToday(0),
      _minutesWorked(0),
      _lastTick(0),
      _minutesCounter(0),
      _hourWorkDone(false),
      _pauseStart(0),
      _isPaused(false) {
}

void HydroController::begin() {
    _relay.begin();
    _relay.off();
}

// =====================================================
//   Логика
// =====================================================

void HydroController::update() {
    // 1. Проверяем условия для работы
    bool pumpRunning = _pumpController->isRunningNow();
    bool canWork = _enabled && pumpRunning;

    // 2. Если мы НЕ МОЖЕМ работать (выключено или насос стоит)
    if (!canWork) {
        _relay.off();
        _workingNow = false;
        
        // Если мы только что перестали работать, запоминаем время начала паузы
        if (!_isPaused) {
            _pauseStart = millis();
            _isPaused = true;
        }
        return; // Выходим, таймер заморожен
    }

    // 3. Если мы МОЖЕМ работать, но были на паузе — корректируем время
    if (_isPaused) {
        unsigned long pauseDuration = millis() - _pauseStart;
        _lastTick += pauseDuration; // Сдвигаем время последнего тика на длительность паузы
        _isPaused = false;
    }

    // 4. Основной таймер (раз в минуту)
    unsigned long now = millis();
    if (now - _lastTick >= 60000) {
        _lastTick = now;
        
        // Сброс счетчика часа, если прошел час
        if (_minutesCounter >= 60) {
            _minutesCounter = 0;
            _hourWorkDone = false; // Новый час - можно снова работать
        }

        // Логика "минут в час" (сколько минут в текущем часу работать)
        if (!_hourWorkDone && _minutesCounter < _minutesPerHour) {
            _workingNow = true;
            _relay.on();
            _minutesWorked++;
        } else {
            _workingNow = false;
            _relay.off();
        }

        _minutesCounter++;
        
        // Если отработали норму минут за этот час - ставим флаг
        if (_minutesCounter >= _minutesPerHour) {
            _hourWorkDone = true;
        }

        // Пересчет ресурса раз в час
        if (_minutesCounter >= 60) {
            // _minutesCounter сбросится в начале следующего тика, но ресурс посчитаем сейчас
            _hoursWorked = _minutesWorked / 60;

            if (_hoursWorked >= 5000) {
                _hoursLeft = 0;
            } else {
                _hoursLeft = 5000 - _hoursWorked;
            }

            if (_hoursWorked >= 500) {
                uint32_t nextClean = ((_hoursWorked / 500) + 1) * 500;
                _hoursToClean = nextClean - _hoursWorked;
            } else {
                _hoursToClean = 500 - _hoursWorked;
            }

            _hoursToday = _hoursWorked; // упрощённо
        }
    }
    
    // 5. Мгновенное включение/выключение реле (не ждем минуты)
    // Если мы можем работать, но норма на этот час еще не выполнена
    if (!_hourWorkDone && _minutesCounter < _minutesPerHour) {
        if (!_workingNow) {
            _workingNow = true;
            _relay.on();
        }
    } else {
        if (_workingNow) {
            _workingNow = false;
            _relay.off();
        }
    }
}

// =====================================================
//   Команды
// =====================================================

bool HydroController::processCommand(const char* cmd) {
    // --- HIDROL_ON ---
    if (strcmp(cmd, "HIDROL_ON") == 0) {
        _enabled = true;
        return true;
    }

    // --- HIDROL_OFF ---
    if (strcmp(cmd, "HIDROL_OFF") == 0) {
        _enabled = false;
        _relay.off();
        _workingNow = false;
        return true;
    }

    // --- TARGET_HIDROL=X (минут в час) ---
    if (strncmp(cmd, "TARGET_HIDROL=", 14) == 0) {
        int val = atoi(cmd + 14);
        if (val >= 0 && val <= 60) {
            _minutesPerHour = (uint8_t)val;
            // Если уменьшили норму, а мы уже отработали больше - сбрасываем флаг
            if (_minutesCounter >= _minutesPerHour) {
                _hourWorkDone = true;
                _relay.off();
                _workingNow = false;
            }
        }
        return true;
    }

    // --- HIDROL_APPLY ---
    if (strcmp(cmd, "HIDROL_APPLY") == 0) {
        update();
        return true;
    }

    return false;
}