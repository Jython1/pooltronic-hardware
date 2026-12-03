#ifndef UV_CONTROLLER_H
#define UV_CONTROLLER_H

#include <Arduino.h>
#include "drivers/relay.h"
#include "services/icommand_handler.h"

class UvController : public ICommandHandler {
public:
    UvController();

    void begin();
    void update();

    bool processCommand(const char* cmd) override;

    bool isEnabled() const { return _enabled; }
    uint32_t getHoursLeft() const { return _hoursLeft; }
    uint32_t getMaxHours() const { return _maxHours; }

private:
    Relay _relay;
    bool _enabled;
    uint32_t _hoursLeft;
    uint32_t _maxHours;
};

#endif