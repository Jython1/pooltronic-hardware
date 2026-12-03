#include "views/party_view.h"
#include "services/nextion.h"
#include "services/koi8.h"

PartyView::PartyView(PartyController* party)
    : _partyController(party) {
}

void PartyView::update() {
    drawStatus();
    drawHours();
    drawTumblers();
}

// Статус: Вечеринка / Отключено
void PartyView::drawStatus() {
    char buf[32];

    if (_partyController->isActive()) {
        toKoi8("Вечеринка", buf, sizeof(buf));
        Nextion::setText("tPartyStatus", buf);
        Nextion::setColor("tPartyStatus", 2016);    // зелёный
    } else {
        toKoi8("Отключено", buf, sizeof(buf));
        Nextion::setText("tPartyStatus", buf);
        Nextion::setColor("tPartyStatus", 50712);   // серый
    }
}

// Часы: всего и осталось
void PartyView::drawHours() {
    Nextion::setValue("nPartyHours", _partyController->getHoursTotal());
    Nextion::setValue("nPartyLeft",  _partyController->getHoursLeft());
}

// Тумблеры
void PartyView::drawTumblers() {
    Nextion::setValue("btParty",  _partyController->isActive() ? 1 : 0);
    Nextion::setValue("btForce",  _partyController->isForceDisinfect() ? 1 : 0);
}