#ifndef RELAY_H
#define RELAY_H

#include <Arduino.h>

class Relay {
private:
    volatile uint8_t* ddrReg;   
    volatile uint8_t* portReg;  
    uint8_t pinBit;             
    bool inverted;              
    bool state;                 

public:
    Relay(volatile uint8_t* ddr, volatile uint8_t* port, uint8_t bit, bool activeLow = false);
    void begin();
    void on();
    void off();
    void toggle();
    bool isOn() const;
};

#endif