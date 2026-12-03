#include "views/home_view.h"

HomeView::HomeView(TemperatureController* temperCtrl)
    : _temperatureController(temperCtrl) {
}

void HomeView::update() {
    drawMainPage();
}

void HomeView::drawMainPage() {
    char buf[16];

    // --- Проверка датчика ---
    if (!_temperatureController->isSensorValid()) {
        // Ошибка датчика
        toKoi8("ОШИБКА ДАТЧИКА", buf, sizeof(buf));
        Nextion::setText("tStatusHome", buf);
        Nextion::setColor("tStatusHome", 63488);   // красный

        // Температуру не показываем (или показываем "---")
        Nextion::setText("tTemper2", "---");
        Nextion::setText("tTargetTemper", "---");
        return;
    }

    // --- Датчик в норме ---
    toKoi8("ВСЁ В НОРМЕ", buf, sizeof(buf));
    Nextion::setText("tStatusHome", buf);
    Nextion::setColor("tStatusHome", 2016);   // зелёный

    // --- Текущая ---
    uint8_t currTemper = (uint8_t)(_temperatureController->getTemperature() + 0.5f);
    formatInt(currTemper, buf, sizeof(buf));

    uint8_t len = strlen(buf);
    if (len < sizeof(buf) - 1) {
        buf[len]     = (char)0x9C;   // °
        buf[len + 1] = '\0';
    }
    Nextion::setText("tTemper2", buf);

    // --- Цель ---
    uint8_t targetTemper = (uint8_t)(_temperatureController->getTargetTemperature() + 0.5f);
    formatInt(targetTemper, buf, sizeof(buf));

    len = strlen(buf);
    if (len < sizeof(buf) - 1) {
        buf[len]     = (char)0x9C;
        buf[len + 1] = '\0';
    }
    Nextion::setText("tTargetTemper", buf);
}