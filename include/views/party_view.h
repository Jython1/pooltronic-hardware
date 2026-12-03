#ifndef PARTY_VIEW_H
#define PARTY_VIEW_H

#include <Arduino.h>
#include "controllers/party_controller.h"

class PartyView {
public:
    PartyView(PartyController* party);
    void update();

private:
    void drawStatus();
    void drawHours();
    void drawTumblers();

    PartyController* _partyController;
};

#endif