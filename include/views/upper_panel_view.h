#ifndef UPPER_PANNEL_H
#define UPPER_PANNEL_H

#include <Arduino.h>
#include "services/nextion.h"
#include "controllers/temper_controller.h"   // ← правильное имя

class UpperPanel {
public:
    UpperPanel(TemperatureController* temp);   // ← указатель
    void update();

private:
    String getTemperatureFormatted();
    TemperatureController* _temperatureController;   // ← указатель
};

#endif