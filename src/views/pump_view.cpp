#include "views/pump_view.h"
#include "services/nextion.h"

PumpView::PumpView(PumpController* pump)
    : _pumpController(pump) {
}

void PumpView::update() {
    drawSchedule();
    drawPriority();
}

// =====================================================
//   Сетка 24 часа (btHour1..btHour24)
// =====================================================

void PumpView::drawSchedule() {
    for (uint8_t i = 0; i < 24; i++) {
        bool active = _pumpController->isHourActive(i);

        Nextion::print("btHour");
        Nextion::printInt(i);   // ← 0..23
        Nextion::print(".val=");
        Nextion::print(active ? "1" : "0");
        Nextion::endCommand();
    }
}

// =====================================================
//   Приоритет
// =====================================================

void PumpView::drawPriority() {
    bool tempPriority = (_pumpController->getPriority() == PumpController::TEMPERATURE);
    Nextion::setValue("btTemperPrio", tempPriority ? 1 : 0);
}