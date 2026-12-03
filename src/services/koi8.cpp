#include "services/koi8.h"

// =====================================================
//   Таблица UTF-8 → KOI8-R
// =====================================================

struct Utf8ToKoi8 {
    uint16_t utf8;
    uint8_t  koi8;
};

const Utf8ToKoi8 TABLE[] PROGMEM = {
    // --- Заглавные ---
    { 0xD090, 0xE1 },  // А
    { 0xD091, 0xE2 },  // Б
    { 0xD092, 0xF7 },  // В
    { 0xD093, 0xE7 },  // Г
    { 0xD094, 0xE4 },  // Д
    { 0xD095, 0xE5 },  // Е
    { 0xD096, 0xF6 },  // Ж
    { 0xD097, 0xFA },  // З
    { 0xD098, 0xE9 },  // И
    { 0xD099, 0xEA },  // Й
    { 0xD09A, 0xEB },  // К
    { 0xD09B, 0xEC },  // Л
    { 0xD09C, 0xED },  // М
    { 0xD09D, 0xEE },  // Н
    { 0xD09E, 0xEF },  // О
    { 0xD09F, 0xF0 },  // П
    { 0xD0A0, 0xF2 },  // Р
    { 0xD0A1, 0xF3 },  // С
    { 0xD0A2, 0xF4 },  // Т
    { 0xD0A3, 0xF5 },  // У
    { 0xD0A4, 0xE6 },  // Ф
    { 0xD0A5, 0xE8 },  // Х
    { 0xD0A6, 0xE3 },  // Ц
    { 0xD0A7, 0xFE },  // Ч
    { 0xD0A8, 0xFB },  // Ш
    { 0xD0A9, 0xFD },  // Щ
    { 0xD0AA, 0xFF },  // Ъ
    { 0xD0AB, 0xF9 },  // Ы
    { 0xD0AC, 0xF8 },  // Ь
    { 0xD0AD, 0xFC },  // Э
    { 0xD0AE, 0xE0 },  // Ю
    { 0xD0AF, 0xF1 },  // Я
    { 0xD081, 0xB3 },  // Ё

    // --- Строчные ---
    { 0xD0B0, 0xC1 },  // а
    { 0xD0B1, 0xC2 },  // б
    { 0xD0B2, 0xD7 },  // в
    { 0xD0B3, 0xC7 },  // г
    { 0xD0B4, 0xC4 },  // д
    { 0xD0B5, 0xC5 },  // е
    { 0xD0B6, 0xD6 },  // ж
    { 0xD0B7, 0xDA },  // з
    { 0xD0B8, 0xC9 },  // и
    { 0xD0B9, 0xCA },  // й
    { 0xD0BA, 0xCB },  // к
    { 0xD0BB, 0xCC },  // л
    { 0xD0BC, 0xCD },  // м
    { 0xD0BD, 0xCE },  // н
    { 0xD0BE, 0xCF },  // о
    { 0xD0BF, 0xD0 },  // п
    { 0xD180, 0xD2 },  // р
    { 0xD181, 0xD3 },  // с
    { 0xD182, 0xD4 },  // т
    { 0xD183, 0xD5 },  // у
    { 0xD184, 0xC6 },  // ф
    { 0xD185, 0xC8 },  // х
    { 0xD186, 0xC3 },  // ц
    { 0xD187, 0xDE },  // ч
    { 0xD188, 0xDB },  // ш
    { 0xD189, 0xDD },  // щ
    { 0xD18A, 0xDF },  // ъ
    { 0xD18B, 0xD9 },  // ы
    { 0xD18C, 0xD8 },  // ь
    { 0xD18D, 0xDC },  // э
    { 0xD18E, 0xC0 },  // ю
    { 0xD18F, 0xD1 },  // я
    { 0xD191, 0xA3 },  // ё

    // --- Спецсимволы ---
    { 0xC2B0, 0x9C },  // °
};

const uint8_t TABLE_SIZE = sizeof(TABLE) / sizeof(TABLE[0]);

// =====================================================
//   toKoi8
// =====================================================

uint8_t toKoi8(const char* utf8, char* out, uint8_t outSize) {
    if (outSize == 0) return 0;

    uint8_t  o = 0;
    uint16_t i = 0;

    while (utf8[i] != '\0' && o < outSize - 1) {
        uint8_t c = (uint8_t)utf8[i];

        // ASCII
        if (c < 0x80) {
            out[o++] = (char)c;
            i++;
            continue;
        }

        // 2-байтный UTF-8
        if ((c == 0xC2 || c == 0xD0 || c == 0xD1) && utf8[i + 1] != '\0') {
            uint16_t code = ((uint16_t)c << 8) | (uint8_t)utf8[i + 1];

            bool found = false;
            for (uint8_t j = 0; j < TABLE_SIZE; j++) {
                Utf8ToKoi8 entry;
                memcpy_P(&entry, &TABLE[j], sizeof(entry));
                if (entry.utf8 == code) {
                    out[o++] = (char)entry.koi8;
                    found = true;
                    break;
                }
            }
            if (!found) out[o++] = '?';

            i += 2;
            continue;
        }

        // 3-байтный UTF-8 — пропускаем
        if (c >= 0xE0 && c <= 0xEF) {
            i += 3;
            continue;
        }

        // Неизвестный
        i++;
        out[o++] = '?';
    }

    out[o] = '\0';
    return o;
}

// =====================================================
//   formatInt
// =====================================================

uint8_t formatInt(int value, char* buf, uint8_t bufSize) {
    if (bufSize < 8) return 0;

    uint8_t i = 0;

    if (value < 0) {
        buf[i++] = '-';
        value = -value;
    }

    char tmp[8];
    uint8_t t = 0;

    if (value == 0) {
        tmp[t++] = '0';
    } else {
        while (value > 0 && t < sizeof(tmp)) {
            tmp[t++] = '0' + (value % 10);
            value /= 10;
        }
    }

    while (t > 0) {
        buf[i++] = tmp[--t];
    }

    buf[i] = '\0';
    return i;
}

// =====================================================
//   formatFloat1
// =====================================================

uint8_t formatFloat1(float value, char* buf, uint8_t bufSize) {
    if (bufSize < 8) return 0;

    uint8_t i = 0;

    if (value < 0) {
        buf[i++] = '-';
        value = -value;
    }

    // Целая часть
    int integer = (int)value;

    if (integer == 0) {
        buf[i++] = '0';
    } else {
        char tmp[8];
        uint8_t t = 0;
        while (integer > 0 && t < sizeof(tmp)) {
            tmp[t++] = '0' + (integer % 10);
            integer /= 10;
        }
        while (t > 0) {
            buf[i++] = tmp[--t];
        }
    }

    // Точка
    buf[i++] = '.';

    // Дробная часть
    float frac = value - (int)value;
    uint8_t fracDigit = (uint8_t)(frac * 10.0f + 0.5f);
    if (fracDigit > 9) fracDigit = 9;
    buf[i++] = '0' + fracDigit;

    buf[i] = '\0';
    return i;
}