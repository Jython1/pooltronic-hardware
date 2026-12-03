#ifndef NEXTION_H
#define NEXTION_H

#include <Arduino.h>

namespace Nextion {

void endCommand();

void print(const String& text);
void print(const char* text);
void printInt(int value);
void printFloat(float value, uint8_t decimals);

// Отправка текстового свойства
void setText(const char* obj, const String& text);
void setText(const char* obj, const char* text);

// Отправка числового значения (для Number, Dual-State, Slider, Gauge)
void setValue(const char* obj, int value);

// Отправка цвета
void setColor(const char* obj, uint16_t color);

}

#endif