#ifndef ICOMMAND_HANDLER_H
#define ICOMMAND_HANDLER_H

#include <Arduino.h>

class ICommandHandler {
public:
    virtual ~ICommandHandler() {}
    virtual bool processCommand(const char* cmd) = 0;
};

#endif