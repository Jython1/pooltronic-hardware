#ifndef KOI8_H
#define KOI8_H

#include <Arduino.h>

// =====================================================
//   Перекодировка UTF-8 → KOI8-R
// =====================================================

// utf8    — входная строка (UTF-8)
// out     — буфер для результата (KOI8-R)
// outSize — размер буфера
// Возвращает длину результата
uint8_t toKoi8(const char* utf8, char* out, uint8_t outSize);

// =====================================================
//   Форматирование чисел
// =====================================================

uint8_t formatInt(int value, char* buf, uint8_t bufSize);

uint8_t formatFloat1(float value, char* buf, uint8_t bufSize);

#endif