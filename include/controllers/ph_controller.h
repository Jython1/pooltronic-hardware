#ifndef PH_CONTROLLER_H
#define PH_CONTROLLER_H

#include <Arduino.h>
#include "drivers/relay.h"
#include "services/icommand_handler.h"

class PhController : public ICommandHandler {
public:
    PhController();

    void begin();
    void update();

    bool processCommand(const char* cmd) override;

    // pH — значение и цель
    float getPh() const { return _ph; }
    float getTargetPh() const { return _targetPh; }

    // Дозатор
    bool isEnabled() const { return _enabled; }
    bool isDosing() const { return _dosing; }

    // Ресурс
    uint32_t getDosesLeft() const { return _dosesLeft; }
    uint16_t getSensorDays() const { return _sensorDays; }
    uint16_t getDaysToCalib() const { return _daysToCalib; }

private:
    bool shouldDose() const;

    Relay _relay;
    float _ph;
    float _targetPh;
    bool  _enabled;
    bool  _dosing;

    // Ресурс
    uint32_t _dosesLeft;
    uint16_t _sensorDays;
    uint16_t _daysToCalib;
};

#endif