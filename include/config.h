#ifndef CONFIG_H
#define CONFIG_H


// ==========================================
//   Аппаратная конфигурация (Pinout)
//   Проект: Контроллер бассейна
//   Плата: Atmega128A
//   Дата создания: 26.08.2026
// ==========================================

//TODO: Узнать про то что такое VD19(за что отвечает)

// ---- Реле на PortA (UV, Pump, Ph-, Thermostat) ----
// VD10A, VD10B, VD10C, VD10D
#define PIN_PUMP_REG    &DDRA
#define PIN_PUMP_PORT   &PORTA
#define PIN_PUMP_BIT    0
#define PIN_PUMP_INV    false

#define PIN_PH_MINUS_REG    &DDRA
#define PIN_PH_MINUS_PORT   &PORTA
#define PIN_PH_MINUS_BIT    1
#define PIN_PH_MINUS_INV    false

#define PIN_THERMOSTAT_REG    &DDRA
#define PIN_THERMOSTAT_PORT   &PORTA
#define PIN_THERMOSTAT_BIT    2
#define PIN_THERMOSTAT_INV    false

#define PIN_UV_REG    &DDRA
#define PIN_UV_PORT   &PORTA
#define PIN_UV_BIT    3
#define PIN_UV_INV    false

// ---- Реле на PortD (Hydrolysis, Fan) ----
// VD19 (Hydrolysis) на PD6, Fan на PD4
#define PIN_HYDROLYSIS_REG    &DDRD
#define PIN_HYDROLYSIS_PORT   &PORTD
#define PIN_HYDROLYSIS_BIT    7
#define PIN_HYDROLYSIS_INV    false

#define PIN_FAN_REG    &DDRD
#define PIN_FAN_PORT   &PORTD
#define PIN_FAN_BIT    4
#define PIN_FAN_INV    false

#define PIN_FAN2_REG    &DDRD
#define PIN_FAN2_PORT   &PORTD
#define PIN_FAN2_BIT    5
#define PIN_FAN2_INV    false

// ---- Реле на PortG (Slave) ----
#define PIN_SLAVE_REG    &DDRG
#define PIN_SLAVE_PORT   &PORTG
#define PIN_SLAVE_BIT    4 
#define PIN_SLAVE_INV    false


#endif