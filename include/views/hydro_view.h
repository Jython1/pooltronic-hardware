#ifndef HYDRO_VIEW_H
#define HYDRO_VIEW_H

#include <Arduino.h>
#include "controllers/hydro_controller.h"

class HydroView {
public:
    HydroView(HydroController* hydro);

    void update();
    void updateDetail();

private:
    void drawStatus();
    void drawMinutes();
    void drawTumbler();
    void drawDetail();

    HydroController* _hydroController;
};

#endif