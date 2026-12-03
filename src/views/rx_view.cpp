#include "views/rx_view.h"
#include "services/nextion.h"
#include "services/koi8.h"


RxView::RxView(RxController* rx)
    : _rxController(rx) {
}

void RxView::update() {
    drawStatus();
    drawCurrent();
    drawTarget();
    drawTumbler();
}

// Статус: Работает / Отключен
void RxView::drawStatus() {
    char buf[32];

    if (_rxController->isEnabled()) {
        toKoi8("Работает", buf, sizeof(buf));
        Nextion::setText("tRxStatus", buf);
        Nextion::setColor("tRxStatus", 2016);    // зелёный
    } else {
        toKoi8("Отключен", buf, sizeof(buf));
        Nextion::setText("tRxStatus", buf);
        Nextion::setColor("tRxStatus", 50712);   // серый
    }
}

// Текущий Rx
void RxView::drawCurrent() {
    char buf[16];
    formatInt(_rxController->getRx(), buf, sizeof(buf));
    Nextion::setText("tRxCurrent", buf);
}

// Цель Rx
void RxView::drawTarget() {
    Nextion::setValue("nTargetRx", _rxController->getTargetRx());
}

// Тумблер вкл/выкл
void RxView::drawTumbler() {
    Nextion::setValue("btRxOn", _rxController->isEnabled() ? 1 : 0);
}