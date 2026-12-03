#ifndef UV_VIEW_H
#define UV_VIEW_H

#include <Arduino.h>
#include "controllers/uv_controller.h"

class UvView {
public:
    UvView(UvController* uv);
    void update();

private:
    void drawStatus();
    void drawHours();
    void drawTumbler();

    UvController* _uvController;
};

#endif