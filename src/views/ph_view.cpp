#include "views/ph_view.h"
#include "services/nextion.h"
#include "services/koi8.h"

PhView::PhView(PhController* ph)
    : _phController(ph) {
}

void PhView::update() {
    drawStatus();
    drawCurrent();
    drawTarget();
    drawTumbler();
}

void PhView::updateDetail() {
    drawDetail();
    drawStatus();
}

// Статус: Работает / Отключен
void PhView::drawStatus() {
    char buf[32];

    if (_phController->isEnabled()) {
        toKoi8("Работает", buf, sizeof(buf));
        Nextion::setText("tPhStatus", buf);
        Nextion::setColor("tPhStatus", 2016);    // зелёный
    } else {
        toKoi8("Отключен", buf, sizeof(buf));
        Nextion::setText("tPhStatus", buf);
        Nextion::setColor("tPhStatus", 50712);   // серый
    }
}

// Текущий pH — с одним знаком
void PhView::drawCurrent() {
    char buf[16];
    formatFloat1(_phController->getPh(), buf, sizeof(buf));

    Nextion::setText("tPhCurrent", buf);      // для страницы pH
    Nextion::setText("tPhCurrent2", buf);     // для страницы дозатора
}

// Цель pH
void PhView::drawTarget() {
    // Целое с одним знаком — показываем в Number или в Text
    // Если nTargetPh — Number, шлём * 10 (7.0 → 70) или меняем компонент
    int v = (int)(_phController->getTargetPh() * 10.0f + 0.5f);
    Nextion::setValue("nTargetPh", v);        // 70 = 7.0
}

// Тумблер вкл/выкл
void PhView::drawTumbler() {
    Nextion::setValue("btPhOn", _phController->isEnabled() ? 1 : 0);
}

// Детали: максимум, работа датчика, до калибровки, остаток качков
void PhView::drawDetail() {
    char buf[16];

    // Максимум pH
    formatFloat1(_phController->getTargetPh(), buf, sizeof(buf));
    Nextion::setText("tPhMax", buf);

    // Работа датчика
    formatInt((int)_phController->getSensorDays(), buf, sizeof(buf));
    Nextion::setText("tSensorDays", buf);

    // До калибровки
    formatInt((int)_phController->getDaysToCalib(), buf, sizeof(buf));
    Nextion::setText("tDaysToCalib", buf);

    // Остаток качков
    formatInt((int)_phController->getDosesLeft(), buf, sizeof(buf));
    Nextion::setText("tDosesLeft", buf);
}