#ifndef SCHEDULE_H
#define SCHEDULE_H

#include <Arduino.h>

class Schedule {
public:
    Schedule();

    void switchHour(uint8_t hour, bool state);
    bool isHourActive(uint8_t hour) const;
    void clear();

    uint32_t toMask() const;
    void fromMask(uint32_t mask);

private:
    bool hours[24];
};

#endif