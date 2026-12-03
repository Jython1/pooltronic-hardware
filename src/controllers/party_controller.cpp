#include "controllers/party_controller.h"
#include "controllers/pump_controller.h"
#include "controllers/hydro_controller.h"
#include <string.h>
#include <stdlib.h>

PartyController::PartyController(PumpController* pump, HydroController* hydro)
    : _pump(pump),
      _hydro(hydro),
      _active(false),
      _hoursTotal(4),
      _hoursLeft(0),
      _forceDisinfect(false),
      _lastTick(0) {
}

void PartyController::begin() {
    _active = false;
    _hoursLeft = 0;
}

void PartyController::update() {
    if (!_active) return;

    unsigned long now = millis();

    // Раз в час — уменьшаем счётчик
    if (now - _lastTick >= 3600000UL) {
        _lastTick = now;

        if (_hoursLeft > 0) _hoursLeft--;

        if (_hoursLeft == 0) {
            stop();
        }
    }
}

void PartyController::start(uint8_t hours) {
    _hoursTotal = hours;
    _hoursLeft = hours;
    _active = true;
    _lastTick = millis();
}

void PartyController::stop() {
    _active = false;
    _hoursLeft = 0;
    _forceDisinfect = false;
}

bool PartyController::processCommand(const char* cmd) {
    // --- GET_PARTY_PAGE ---
    if (strcmp(cmd, "GET_PARTY_PAGE") == 0) {
        return true;
    }

    // --- SET_PARTY_HOURS=X ---
    if (strncmp(cmd, "SET_PARTY_HOURS=", 16) == 0) {
        int val = atoi(cmd + 16);
        if (val >= 1 && val <= 24) {
            _hoursTotal = (uint8_t)val;
        }
        return true;
    }

    // --- PARTY_START ---
    if (strcmp(cmd, "PARTY_START") == 0) {
        start(_hoursTotal);
        return true;
    }

    // --- PARTY_STOP ---
    if (strcmp(cmd, "PARTY_STOP") == 0) {
        stop();
        return true;
    }

    // --- SET_PARTY_FORCE_DISINFECT=1/0 ---
    if (strncmp(cmd, "SET_PARTY_FORCE_DISINFECT=", 26) == 0) {
        _forceDisinfect = (atoi(cmd + 26) == 1);
        return true;
    }

    return false;
}