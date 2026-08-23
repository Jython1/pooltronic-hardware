#ifndef RELAY_H
#define RELAY_H

#include <Arduino.h>

class Relay {
private:
    uint8_t pinBit;     // Номер бита в PORTD (0, 1, 2, ...)
    bool inverted;       // true, если реле включается низким уровнем (активно LOW)
    bool state;           // true = реле сейчас включено (логически)
    unsigned long offAt;  // millis(), когда нужно выключить (0 = таймер не установлен)

public:
    // activeLow = true, если ваш модуль реле включается по низкому уровню на входе.
    // По умолчанию false (активный HIGH), как в вашей рабочей связке DDRD=0xFF/PORTD=0xFF.
    Relay(uint8_t bit, bool activeLow = false);

    void begin();
    void on();
    void off();
    void toggle();
    bool isOn() const;

    // Неблокирующее включение на заданное время (мс).
    // Требует регулярного вызова update() в loop().
    void onFor(unsigned long ms);
    void update();
};

#endif