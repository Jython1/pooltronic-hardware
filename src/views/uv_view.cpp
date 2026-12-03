#include "views/uv_view.h"
#include "services/nextion.h"
#include "services/koi8.h"

UvView::UvView(UvController* uv)
    : _uvController(uv) {
}

void UvView::update() {
    drawStatus();
    drawHours();
    drawTumbler();
}

// Статус: Работает / Отключен
void UvView::drawStatus() {
    char buf[32];

    if (_uvController->isEnabled()) {
        toKoi8("Работает", buf, sizeof(buf));
        Nextion::setText("tUVStatus", buf);
        Nextion::setColor("tUVStatus", 2016);    // зелёный
    } else {
        toKoi8("Отключен", buf, sizeof(buf));
        Nextion::setText("tUVStatus", buf);
        Nextion::setColor("tUVStatus", 50712);   // серый
    }
}

// Часов до замены + максимум
void UvView::drawHours() {
    char buf[16];

    formatInt((int)_uvController->getHoursLeft(), buf, sizeof(buf));
    Nextion::setText("tUVHoursLeft", buf);

    formatInt((int)_uvController->getMaxHours(), buf, sizeof(buf));
    Nextion::setText("tUVMax", buf);
}

// Тумблер вкл/выкл
void UvView::drawTumbler() {
    Nextion::setValue("btUVOn", _uvController->isEnabled() ? 1 : 0);
}