#ifndef PUMP_CONTROLLER_H
#define PUMP_CONTROLLER_H

#include <stdint.h>
#include "drivers/relay.h"
#include "models/schedule.h"
#include "controllers/temper_controller.h"
#include "services/icommand_handler.h" // Добавлено

// Добавлено наследование : public ICommandHandler
class PumpController : public ICommandHandler { 
public:
    enum Priority {
        TIMER,
        TEMPERATURE,
        FLOW
    };

    PumpController(Schedule* schedule, TemperatureController* temperController);

    void begin();
    void setEnabled(bool on);
    void setPriority(Priority p);
    void setCurrentHour(uint8_t hour);

    Priority getPriority() const;
    bool isHourActive(uint8_t hour) const;
    uint8_t getActiveHours() const;
    bool isRunningNow() const;
    bool isEnabled() const { return _enabled; }

    void update();
    
    // Добавлено override
    bool processCommand(const char* cmd) override; 

private:
    Schedule* _schedule;
    TemperatureController* _temperatureController;
    Relay _relay;
    Relay _heaterRelay;

    bool _enabled;
    bool _isPriorityActive; 
    Priority _priority;
    uint8_t _currentHour;
    bool _lastState;
    bool _heatState;

    bool isHeatingNeeded() const;
    bool shouldPumpRun() const;
    void _updateHardware();
};

#endif