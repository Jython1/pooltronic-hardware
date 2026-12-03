#include "views/upper_panel_view.h"
#include "services/nextion.h"

#include "services/koi8.h"

UpperPanel::UpperPanel(TemperatureController* temp)
    : _temperatureController(temp) {
}

void UpperPanel::update() {
    char buf[16];
    formatInt((int)(_temperatureController->getTemperature() + 0.5f), buf, sizeof(buf));
    
    uint8_t len = strlen(buf);
    if (len < sizeof(buf) - 1) {
        buf[len]     = (char)0x9C;
        buf[len + 1] = '\0';
    }
    Nextion::setText("tTemper", buf);
}