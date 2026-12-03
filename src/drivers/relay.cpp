#include "drivers/relay.h"

Relay::Relay(volatile uint8_t* ddr, volatile uint8_t* port, uint8_t bit, bool activeLow) {
    ddrReg = ddr;
    portReg = port;
    pinBit = bit;
    inverted = activeLow;
    state = false;
}

void Relay::begin() {
    *ddrReg |= (1 << pinBit);
    off();
}

void Relay::on() {
    if (inverted) {
        *portReg &= ~(1 << pinBit);
    } else {
        *portReg |= (1 << pinBit);
    }
    state = true;
}

void Relay::off() {
    if (inverted) {
        *portReg |= (1 << pinBit);
    } else {
        *portReg &= ~(1 << pinBit);
    }
    state = false;
}

void Relay::toggle() {
    if (isOn()) off();
    else on();
}

bool Relay::isOn() const {
    return state;
}