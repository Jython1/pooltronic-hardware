#ifndef PH_VIEW_H
#define PH_VIEW_H

#include <Arduino.h>
#include "controllers/ph_controller.h"

class PhView {
public:
    PhView(PhController* ph);
    void update();        // страница «Установка pH»
    void updateDetail();  // «Дозатор pH-» → подробнее

private:
    void drawStatus();
    void drawCurrent();
    void drawTarget();
    void drawTumbler();
    void drawDetail();

    PhController* _phController;
};

#endif