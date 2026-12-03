#ifndef PUMP_VIEW_H
#define PUMP_VIEW_H

#include <Arduino.h>
#include "controllers/pump_controller.h"

class PumpView {
public:
    PumpView(PumpController* pump);
    void update();

private:
    void drawSchedule();
    void drawPriority();

    PumpController* _pumpController;
};

#endif