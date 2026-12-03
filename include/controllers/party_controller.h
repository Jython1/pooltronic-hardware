#ifndef PARTY_CONTROLLER_H
#define PARTY_CONTROLLER_H

#include <Arduino.h>
#include "services/icommand_handler.h"

class PumpController;
class HydroController;

class PartyController : public ICommandHandler {
public:
    PartyController(PumpController* pump, HydroController* hydro);

    void begin();
    void update();

    bool processCommand(const char* cmd) override;

    // Состояние
    bool isActive() const { return _active; }
    uint8_t getHoursTotal() const { return _hoursTotal; }
    uint8_t getHoursLeft() const { return _hoursLeft; }
    bool isForceDisinfect() const { return _forceDisinfect; }

    void start(uint8_t hours);
    void stop();

private:
    PumpController*  _pump;
    HydroController* _hydro;

    bool _active;
    uint8_t _hoursTotal;
    uint8_t _hoursLeft;
    bool _forceDisinfect;

    unsigned long _lastTick;
};

#endif