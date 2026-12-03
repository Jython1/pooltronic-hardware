#include "services/nextion.h"

namespace Nextion {

void endCommand() {
    Serial1.write(0xFF);
    Serial1.write(0xFF);
    Serial1.write(0xFF);
}

void print(const String& text) {
    Serial1.print(text);
}

void print(const char* text) {
    Serial1.print(text);
}

void printInt(int value) {
    Serial1.print(value);
}

void printFloat(float value, uint8_t decimals) {
    Serial1.print(value, decimals);
}

// Текстовое свойство через String
void setText(const char* obj, const String& text) {
    Serial1.print(obj);
    Serial1.print(".txt=\"");
    Serial1.print(text);
    Serial1.print("\"");
    endCommand();
}

// Текстовое свойство через const char*
void setText(const char* obj, const char* text) {
    Serial1.print(obj);
    Serial1.print(".txt=\"");
    Serial1.print(text);
    Serial1.print("\"");
    endCommand();
}

// Числовое значение — .val
void setValue(const char* obj, int value) {
    Serial1.print(obj);
    Serial1.print(".val=");
    Serial1.print(value);
    endCommand();
}

// Цвет текста — .pco
void setColor(const char* obj, uint16_t color) {
    Serial1.print(obj);
    Serial1.print(".pco=");
    Serial1.print(color);
    endCommand();
}

}