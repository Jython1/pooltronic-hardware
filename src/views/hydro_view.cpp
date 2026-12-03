#include "views/hydro_view.h"
#include "services/nextion.h"
#include "services/koi8.h"

HydroView::HydroView(HydroController* hydro)
    : _hydroController(hydro) {
}

void HydroView::update() {
    drawStatus();
    drawMinutes();
    drawTumbler();
}

void HydroView::updateDetail() {
    drawDetail();
}

// =====================================================
//   Статус: Отключен / Работает / Ожидание
// =====================================================

void HydroView::drawStatus() {
    char buf[32];

    if (!_hydroController->isEnabled()) {
        // Выключено пользователем
        toKoi8("Отключен", buf, sizeof(buf));
        Nextion::setText("tHydrolStatus", buf);
        Nextion::setColor("tHydrolStatus", 50712);   // серый
    } else if (_hydroController->isWorking()) {
        // Включено и работает
        toKoi8("Работает", buf, sizeof(buf));
        Nextion::setText("tHydrolStatus", buf);
        Nextion::setColor("tHydrolStatus", 2016);    // зелёный
    } else {
        // Включено, но не работает (ожидание насоса или пауза)
        toKoi8("Ожидание", buf, sizeof(buf));
        Nextion::setText("tHydrolStatus", buf);
        Nextion::setColor("tHydrolStatus", 65504);   // жёлтый
    }
}

// =====================================================
//   Минут в час
// =====================================================

void HydroView::drawMinutes() {
    Nextion::setValue("nTargetHidrol", (int)_hydroController->getMinutesPerHour());
}

// =====================================================
//   Тумблер
// =====================================================

void HydroView::drawTumbler() {
    Nextion::setValue("btHidrolOn", _hydroController->isEnabled() ? 1 : 0);
}

// =====================================================
//   Детали
// =====================================================

void HydroView::drawDetail() {
    char buf[16];

    formatInt((int)_hydroController->getHoursWorked(), buf, sizeof(buf));
    Nextion::setText("tHWorkH", buf);

    formatInt((int)_hydroController->getHoursLeft(), buf, sizeof(buf));
    Nextion::setText("tHHoursLeft", buf);

    formatInt((int)_hydroController->getHoursToClean(), buf, sizeof(buf));
    Nextion::setText("tHToClean", buf);

    formatInt((int)_hydroController->getHoursToday(), buf, sizeof(buf));
    Nextion::setText("tHDayCount", buf);

    drawStatus();
}