#ifndef HEATER_VIEW_H
#define HEATER_VIEW_H

#include <Arduino.h>
#include "controllers/temper_controller.h"
#include "controllers/heater_controller.h"

class HeaterView {
public:
    HeaterView(TemperatureController* temp, HeaterController* heater);
    void update();
    void drawCurrent();

private:
    void drawStatus();
    
    void drawTarget();
    void drawTumblers();

    TemperatureController* _temperatureController;
    HeaterController*      _heaterController;
};

#endif