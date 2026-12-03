#ifndef RX_CONTROLLER_H
#define RX_CONTROLLER_H

#include <Arduino.h>
#include "services/icommand_handler.h"

class RxController : public ICommandHandler {
public:
    RxController();

    void begin();
    void update();

    bool processCommand(const char* cmd) override;

    // Rx — значение и цель
    int getRx() const { return _rx; }
    int getTargetRx() const { return _targetRx; }

    bool isEnabled() const { return _enabled; }

    // Ресурс датчика
    uint16_t getSensorDays() const { return _sensorDays; }
    uint16_t getDaysToCalib() const { return _daysToCalib; }

private:
    int  _rx;
    int  _targetRx;
    bool _enabled;

    uint16_t _sensorDays;
    uint16_t _daysToCalib;
};

#endif