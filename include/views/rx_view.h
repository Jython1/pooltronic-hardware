#ifndef RX_VIEW_H
#define RX_VIEW_H

#include <Arduino.h>
#include "controllers/rx_controller.h"

class RxView {
public:
    RxView(RxController* rx);
    void update();

private:
    void drawStatus();
    void drawCurrent();
    void drawTarget();
    void drawTumbler();

    RxController* _rxController;
};

#endif