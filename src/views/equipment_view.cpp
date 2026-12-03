#include "views/equipment_view.h"
#include "services/nextion.h"
#include "services/koi8.h"


EquipmentView::EquipmentView(PumpController* pump,
                             HydroController* hydro,
                             PhController* ph,
                             UvController* uv)
    : _pump(pump),
      _hydro(hydro),
      _ph(ph),
      _uv(uv) {
}

void EquipmentView::update() {
    drawPump();
    drawHidrol();
    drawAcid();
    drawUV();
}

// =====================================================
//   Насос
// =====================================================

void EquipmentView::drawPump() {
    uint8_t hours = _pump->getActiveHours();
    bool running = _pump->isRunningNow();

    char buf[16];
    formatInt(hours, buf, sizeof(buf));
    Nextion::setText("tPumpHours", buf);

    if (running) {
        toKoi8("Работает", buf, sizeof(buf));
        Nextion::setText("tPumpStatus", buf);
        Nextion::setColor("tPumpStatus", 2016);
    } else if (hours == 0) {
        toKoi8("Отключен", buf, sizeof(buf));
        Nextion::setText("tPumpStatus", buf);
        Nextion::setColor("tPumpStatus", 50712);
    } else {
        toKoi8("Ожидание", buf, sizeof(buf));
        Nextion::setText("tPumpStatus", buf);
        Nextion::setColor("tPumpStatus", 65504);
    }
}

// =====================================================
//   Гидролиз
// =====================================================

void EquipmentView::drawHidrol() {
    // Статус
    char buf[32];
    if (!_hydro->isEnabled()) {
        // Выключено пользователем
        toKoi8("Отключен", buf, sizeof(buf));
        Nextion::setText("tHidroStatus", buf);
        Nextion::setColor("tHidroStatus", 50712);   // серый
    } else if (_hydro->isWorking()) {
        // Включено и работает
        toKoi8("Работает", buf, sizeof(buf));
        Nextion::setText("tHidroStatus", buf);
        Nextion::setColor("tHidroStatus", 2016);    // зелёный
    } else {
        // Включено, но не работает (ожидание насоса или пауза)
        toKoi8("Ожидание", buf, sizeof(buf));
        Nextion::setText("tHidroStatus", buf);
        Nextion::setColor("tHidroStatus", 65504);   // жёлтый
    }

    // Минут в час
    char buf2[8];
    formatInt((int)_hydro->getMinutesPerHour(), buf2, sizeof(buf2));
    Nextion::setText("tHidroTimer", buf2);
}

// =====================================================
//   pH-дозатор
// =====================================================

void EquipmentView::drawAcid() {
    char buf[32];

    // Статус
    if (_ph->isEnabled()) {
        toKoi8("Работает", buf, sizeof(buf));
        Nextion::setText("tAcidStatus", buf);
        Nextion::setColor("tAcidStatus", 2016);
    } else {
        toKoi8("Отключен", buf, sizeof(buf));
        Nextion::setText("tAcidStatus", buf);
        Nextion::setColor("tAcidStatus", 50712);
    }

    // Цель pH
    char buf2[16];
    formatFloat1(_ph->getTargetPh(), buf2, sizeof(buf2));
    Nextion::setText("tAcidTarget", buf2);
}

// =====================================================
//   УФ-лампа
// =====================================================

void EquipmentView::drawUV() {
    char buf[32];

    // Статус
    if (_uv->isEnabled()) {
        toKoi8("Работает", buf, sizeof(buf));
        Nextion::setText("tUVStatus", buf);
        Nextion::setColor("tUVStatus", 2016);
    } else {
        toKoi8("Отключен", buf, sizeof(buf));
        Nextion::setText("tUVStatus", buf);
        Nextion::setColor("tUVStatus", 50712);
    }

    // Ресурс
    char buf2[16];
    formatInt((int)_uv->getHoursLeft(), buf2, sizeof(buf2));
    Nextion::setText("tUVHoursLeft", buf2);
}