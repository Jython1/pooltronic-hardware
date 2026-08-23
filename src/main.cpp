#include <Arduino.h>
#include "relay.h"

// ДИАГНОСТИЧЕСКИЙ РЕЖИМ для определения распиновки PORTD, через класс Relay.
// Не для боевой работы — временная прошивка для теста.

// Создаём по одному объекту Relay на каждый бит PORTD (0..7).
// Если у какого-то реле активный уровень LOW — поменяйте
// второй аргумент на true для соответствующего индекса.
Relay relays[8] = {
    Relay(0), Relay(1), Relay(2), Relay(3),
    Relay(4), Relay(5), Relay(6), Relay(7)
};

void allRelaysTest() {
    Serial.println("=== Шаг 1: включаем ВСЕ реле разом ===");
    for (uint8_t i = 0; i < 8; i++) relays[i].on();
    delay(1000);
    for (uint8_t i = 0; i < 8; i++) relays[i].off();
    delay(1000);
}

void singleBitTest() {
    Serial.println("=== Шаг 2: включаем каждое реле по отдельности ===");
    for (uint8_t i = 0; i < 8; i++) {
        Serial.print("Relay[");
        Serial.print(i);
        Serial.println("] -> ВКЛ");

        relays[i].on();
        delay(3000);   // время посмотреть/послушать

        relays[i].off();
        Serial.print("Relay[");
        Serial.print(i);
        Serial.println("] -> ВЫКЛ");
        delay(1000);   // пауза перед следующим
    }
}

void setup() {
    Serial.begin(9600);

    // Настраиваем ВСЕ порты от A до G на вход (в режим "выключено")
    DDRA = 0x00; DDRB = 0x00; DDRC = 0x00; DDRD = 0x00;
    DDRE = 0x00; DDRF = 0x00; DDRG = 0x00;

    PORTA = 0x00; PORTB = 0x00; PORTC = 0x00; PORTD = 0x00;
    PORTE = 0x00; PORTF = 0x00; PORTG = 0x00;

    for (uint8_t i = 0; i < 8; i++) relays[i].begin();

    delay(2000); // время подготовиться перед началом теста
}

void loop() {
    allRelaysTest();
    delay(1000);
    singleBitTest();

    Serial.println("--- Полный круг завершён, повтор через 5 секунд ---");
    delay(5000);
}