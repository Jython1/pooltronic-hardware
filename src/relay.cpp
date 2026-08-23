#include "relay.h"

Relay::Relay(uint8_t bit, bool activeLow) {
    pinBit = bit;
    inverted = activeLow;
    state = false;
    offAt = 0;
}

void Relay::begin() {
    DDRD |= (1 << pinBit);  // Настраиваем бит как выход
    off();                  // Сразу гарантируем выключенное состояние
}

void Relay::on() {
    if (inverted) {
        PORTD &= ~(1 << pinBit);
    } else {
        PORTD |= (1 << pinBit);
    }
    state = true;
}

void Relay::off() {
    if (inverted) {
        PORTD |= (1 << pinBit);
    } else {
        PORTD &= ~(1 << pinBit);
    }
    state = false;
    offAt = 0;
}

void Relay::toggle() {
    PORTD ^= (1 << pinBit);
    state = !state;
}

bool Relay::isOn() const {
    return state;
}

void Relay::onFor(unsigned long ms) {
    on();
    offAt = millis() + ms;
}

void Relay::update() {
    if (state && offAt != 0 && millis() >= offAt) {
        off();
    }
}