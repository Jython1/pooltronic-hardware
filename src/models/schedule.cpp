#include "models/schedule.h"

Schedule::Schedule() {
    clear();
}

void Schedule::switchHour(uint8_t hour, bool state) {
    if (hour < 24) {
        hours[hour] = state;
    }
}

bool Schedule::isHourActive(uint8_t hour) const {
    if (hour < 24) {
        return hours[hour];
    }
    return false;
}

void Schedule::clear() {
    for (uint8_t i = 0; i < 24; i++) {
        hours[i] = false;
    }
}

uint32_t Schedule::toMask() const {
    uint32_t mask = 0;
    for (uint8_t i = 0; i < 24; i++) {
        if (hours[i]) {
            mask |= (1UL << i);
        }
    }
    return mask;
}

void Schedule::fromMask(uint32_t mask) {
    for (uint8_t i = 0; i < 24; i++) {
        hours[i] = (mask & (1UL << i)) != 0;
    }
}