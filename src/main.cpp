#include <Arduino.h>
#include "config.h"
#include "relay.h"

// Создаем объекты на основе конфигурации
Relay pump(PIN_PUMP_REG, PIN_PUMP_PORT, PIN_PUMP_BIT, PIN_PUMP_INV);
Relay ph_minus(PIN_PH_MINUS_REG, PIN_PH_MINUS_PORT, PIN_PH_MINUS_BIT, PIN_PH_MINUS_INV);
Relay thermostat(PIN_THERMOSTAT_REG, PIN_THERMOSTAT_PORT, PIN_THERMOSTAT_BIT, PIN_THERMOSTAT_INV);
Relay uv(PIN_UV_REG, PIN_UV_PORT, PIN_UV_BIT, PIN_UV_INV);

Relay hydrolysis(PIN_HYDROLYSIS_REG, PIN_HYDROLYSIS_PORT, PIN_HYDROLYSIS_BIT, PIN_HYDROLYSIS_INV);
Relay fan(PIN_FAN_REG, PIN_FAN_PORT, PIN_FAN_BIT, PIN_FAN_INV);

Relay slave(PIN_SLAVE_REG, PIN_SLAVE_PORT, PIN_SLAVE_BIT, PIN_SLAVE_INV);

void setup() {
    
    Serial.begin(9600);
    hydrolysis.begin();

    // Диагностический тест: все реле по очереди
    Serial.println("Тест реле:");
    
    hydrolysis.on(); delay(20000); hydrolysis.off();
    
    Serial.println("Тест завершен!");
    


}

void loop() {

}