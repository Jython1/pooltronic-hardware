#ifndef HEATER_CONTROLLER_H
#define HEATER_CONTROLLER_H

#include <Arduino.h>
#include "drivers/relay.h"
#include "controllers/temper_controller.h"
#include "controllers/pump_controller.h"
#include "services/icommand_handler.h"

class HeaterController : public ICommandHandler {
public:
    HeaterController(TemperatureController* temp,
                     PumpController* pump);

    void begin();
    void update();

    bool processCommand(const char* cmd) override;

    bool isEnabled() const { return _enabled; }
    bool isHeating() const { return _relay.isOn(); }

    void setPumpRunning(bool running) { _pumpRunning = running; }

private:
    TemperatureController* _temperatureController;
    PumpController*        _pumpController;
    Relay _relay;

    bool _enabled;
    bool _pumpRunning;
};

#endif