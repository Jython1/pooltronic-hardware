#include "views/heater_view.h"
#include "services/nextion.h"
#include "services/koi8.h"

HeaterView::HeaterView(TemperatureController* temp, HeaterController* heater)
    : _temperatureController(temp),
      _heaterController(heater) {
}

void HeaterView::update() {
    drawStatus();
    drawCurrent();
    drawTarget();
    drawTumblers();
}

// =====================================================
//   Статус: Греет / Ожидание / Отключен / МОРОЗ!
// =====================================================

void HeaterView::drawStatus() {
    char buf[32];

    if (_temperatureController->isFrostAlarm()) {
        toKoi8("МОРОЗ!", buf, sizeof(buf));
        Nextion::setText("tHeatStatus", buf);
        Nextion::setColor("tHeatStatus", 63488);      // красный
    } else if (_heaterController->isHeating()) {
        toKoi8("Греет", buf, sizeof(buf));
        Nextion::setText("tHeatStatus", buf);
        Nextion::setColor("tHeatStatus", 2016);       // зелёный
    } else if (_heaterController->isEnabled()) {
        toKoi8("Ожидание", buf, sizeof(buf));
        Nextion::setText("tHeatStatus", buf);
        Nextion::setColor("tHeatStatus", 65504);      // жёлтый
    } else {
        toKoi8("Отключен", buf, sizeof(buf));
        Nextion::setText("tHeatStatus", buf);
        Nextion::setColor("tHeatStatus", 50712);      // серый
    }
}

// =====================================================
//   Текущая температура
// =====================================================

void HeaterView::drawCurrent() {
    char buf[16];

    uint8_t t = (uint8_t)(_temperatureController->getTemperature() + 0.5f);
    formatInt(t, buf, sizeof(buf));

    // Добавляем ° в KOI8-R
    uint8_t len = strlen(buf);
    if (len < sizeof(buf) - 1) {
        buf[len]     = (char)0x9C;
        buf[len + 1] = '\0';
    }

    Nextion::setText("tCurrTemper", buf);
}

// =====================================================
//   Цель (Number)
// =====================================================

void HeaterView::drawTarget() {
    int t = (int)(_temperatureController->getTargetTemperature() + 0.5f);
    Nextion::setValue("nTargetTemper", t);
}

// =====================================================
//   Тумблеры
// =====================================================

void HeaterView::drawTumblers() {
    Nextion::setValue("btHeatOn",    _heaterController->isEnabled() ? 1 : 0);
    Nextion::setValue("btIsWarning", _temperatureController->isFreezeWarningOn() ? 1 : 0);
}