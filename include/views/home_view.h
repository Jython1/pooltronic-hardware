#ifndef HOME_VIEW_H
#define HOME_VIEW_H

#include <Arduino.h>
#include "controllers/temper_controller.h"
#include "services/nextion.h"
#include "services/koi8.h"

class HomeView{
public:
    HomeView(TemperatureController* temperCtrl);
    void update();

private:
    void drawMainPage();

    TemperatureController* _temperatureController;
};

#endif