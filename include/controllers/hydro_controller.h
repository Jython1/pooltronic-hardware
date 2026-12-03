#ifndef HYDRO_CONTROLLER_H
#define HYDRO_CONTROLLER_H

#include <Arduino.h>
#include "drivers/relay.h"
#include "controllers/pump_controller.h"
#include "services/icommand_handler.h"

class HydroController : public ICommandHandler {
public:
    HydroController(PumpController* pump);

    void begin();
    void update();

    bool processCommand(const char* cmd) override;

    // Геттеры для View
    bool isEnabled() const { return _enabled; }
    bool isWorking() const { return _workingNow; }
    uint8_t getMinutesPerHour() const { return _minutesPerHour; }

    uint32_t getHoursWorked() const { return _hoursWorked; }
    uint32_t getHoursLeft() const { return _hoursLeft; }
    uint32_t getHoursToClean() const { return _hoursToClean; }
    uint32_t getHoursToday() const { return _hoursToday; }

private:
    Relay _relay;
    PumpController* _pumpController;

    bool _enabled;              // Включен ли гидролиз пользователем (тумблер)
    uint8_t _minutesPerHour;    // Сколько минут в час должен работать (TARGET)
    bool _workingNow;           // Работает ли реле прямо сейчас

    // Счетчики ресурса
    uint32_t _hoursWorked;
    uint32_t _hoursLeft;
    uint32_t _hoursToClean;
    uint32_t _hoursToday;
    uint32_t _minutesWorked;

    // Таймеры
    unsigned long _lastTick;    // Время последнего тика (для минут)
    uint8_t _minutesCounter;    // Счетчик минут внутри текущего часа (0-59)
    bool _hourWorkDone;         // Отработали ли мы свою норму минут в этом часе

    // Пауза
    unsigned long _pauseStart;
    bool _isPaused;
};

#endif