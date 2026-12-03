#ifndef APP_H
#define APP_H

#include <Arduino.h>
#include <RTClib.h> // ДОБАВЛЕНО: для работы с RTC и DateTime

#include "models/schedule.h"
#include "controllers/temper_controller.h" // Исправлено название
#include "controllers/pump_controller.h"
#include "controllers/heater_controller.h"
#include "controllers/uv_controller.h"
#include "controllers/hydro_controller.h"
#include "controllers/ph_controller.h"
#include "controllers/rx_controller.h"
#include "controllers/party_controller.h"
#include "views/upper_panel_view.h" // Уточнено название
#include "views/equipment_view.h"
#include "views/home_view.h"
#include "views/heater_view.h"
#include "views/pump_view.h"
#include "views/uv_view.h"
#include "views/hydro_view.h"
#include "views/ph_view.h"
#include "views/rx_view.h"
#include "views/party_view.h"
#include "services/icommand_handler.h" // Исправлен путь

class App {
public:
    App();
    void setup();
    void loop();

private:
    // --- Модели ---
    Schedule _schedule;
    RTC_DS3231 _rtc; // ДОБАВЛЕНО: Объект RTC (если у вас другая модель, например RTC_DS1307, замените)

    // --- Контроллеры ---
    TemperatureController _temperatureController;
    PumpController        _pumpController;
    HeaterController      _heaterController;
    UvController          _uvController; // ИСПРАВЛЕНО: UvController (с маленькой v)
    HydroController       _hydroController;
    PhController          _phController;
    RxController          _rxController;
    PartyController       _partyController;

    // --- Views ---
    UpperPanel      _upperPanel; 
    EquipmentView   _equipmentView;
    HomeView        _homeView;
    HeaterView      _heaterView;
    PumpView        _pumpView;
    UvView          _uvView; 
    HydroView       _hydroView;
    PhView          _phView;
    RxView          _rxView;
    PartyView       _partyView;

    // --- Обработчики команд ---
    ICommandHandler* _handlers[12]; 
    uint8_t _handlerCount;

    // --- Буфер UART ---
    char _rxBuffer[32];
    uint8_t _rxIndex;

    // --- Состояние приложения ---
    enum Page {
        MAIN_PAGE,
        EQUIPMENT,
        HEAT_PAGE,
        UV_PAGE,
        HIDROL_PAGE,
        HIDROL_PAGE2,
        PH_PAGE,
        PH_DOSER_PAGE,
        RX_PAGE,
        PARTY_PAGE
    };
    
    Page _currentPage;
    
    bool _rtcOk; 

    void processUart();
    void processPageCommand(const char* cmd);
};

#endif // APP_H