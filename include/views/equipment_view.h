#ifndef EQUIPMENT_VIEW_H
#define EQUIPMENT_VIEW_H

#include <Arduino.h>
#include "controllers/pump_controller.h"
#include "controllers/hydro_controller.h"
#include "controllers/ph_controller.h"
#include "controllers/uv_controller.h"

class EquipmentView {
public:
    EquipmentView(PumpController* pump,
                  HydroController* hydro,
                  PhController* ph,
                  UvController* uv);

    void update();

private:
    void drawPump();
    void drawHidrol();
    void drawAcid();
    void drawUV();

    PumpController*  _pump;
    HydroController* _hydro;
    PhController*    _ph;
    UvController*    _uv;
};

#endif