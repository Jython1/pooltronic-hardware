#include "app.h"
#include <string.h>

// =====================================================
//   Конструктор
// =====================================================

App::App()
    : _temperatureController(),
      _pumpController(&_schedule, &_temperatureController),
      _heaterController(&_temperatureController, &_pumpController),
      _uvController(),
      _hydroController(&_pumpController),
      _phController(),
      _rxController(),
      _partyController(&_pumpController, &_hydroController),
      _upperPanel(&_temperatureController),
      _equipmentView(&_pumpController, &_hydroController, &_phController, &_uvController),
      _homeView(&_temperatureController),
      _heaterView(&_temperatureController, &_heaterController), 
      _pumpView(&_pumpController),
      _uvView(&_uvController),
      _hydroView(&_hydroController),
      _phView(&_phController),
      _rxView(&_rxController),
      _partyView(&_partyController),
      _handlerCount(0),
      _rxIndex(0),
      _currentPage(MAIN_PAGE),
      _rtcOk(false) { // Инициализируем флаг в конструкторе
}

// =====================================================
//   Инициализация
// =====================================================

void App::setup() {
    Serial1.begin(115200);

    // Проверяем RTC и сохраняем результат
    _rtcOk = _rtc.begin();
    
    // Инициализация всех контроллеров
    _temperatureController.begin();
    _pumpController.begin();
    _heaterController.begin();
    _uvController.begin();
    _hydroController.begin();
    _phController.begin();
    _rxController.begin();
    //_partyController.begin();

    // Регистрация обработчиков команд (Chain of Responsibility)
    _handlers[_handlerCount++] = &_temperatureController;
    _handlers[_handlerCount++] = &_pumpController;
    _handlers[_handlerCount++] = &_heaterController;
    _handlers[_handlerCount++] = &_uvController;
    _handlers[_handlerCount++] = &_hydroController;
    _handlers[_handlerCount++] = &_phController;
    _handlers[_handlerCount++] = &_rxController;
    _handlers[_handlerCount++] = &_partyController;

    _rxIndex = 0;
}

// =====================================================
//   Главный цикл
// =====================================================

void App::loop() {
    // 1. Читаем UART в начале, чтобы сразу обработать возможные нажатия кнопок
    processUart();

    // 2. Безопасное обновление времени
    if (_rtcOk) {
        DateTime now = _rtc.now();
        _pumpController.setCurrentHour(now.hour());
    } else {
        // Если RTC не найден, ставим 0, чтобы насос не включался хаотично по таймеру
        _pumpController.setCurrentHour(0); 
    }

    // 3. Обновление контроллеров (Строгий порядок)
    _temperatureController.update();
    
    // Насос обновляется ДО нагревателя, чтобы нагреватель знал актуальный статус насоса
    _pumpController.update(); 
    
    _heaterController.setPumpRunning(_pumpController.isRunningNow());
    _heaterController.update();
    
    _uvController.update();
    _hydroController.update();
    _phController.update();
    _rxController.update();
    _partyController.update();

    // 4. Обновление интерфейса (View)
    _upperPanel.update();

    // Отрисовываем только активную страницу
    if (_currentPage == MAIN_PAGE)           _homeView.update();
    else if (_currentPage == EQUIPMENT)      _equipmentView.update();
    else if (_currentPage == HEAT_PAGE)      _heaterView.drawCurrent();
    else if (_currentPage == UV_PAGE)        _uvView.update();
    //else if (_currentPage == HIDROL_PAGE)  _hydroView.update();
    else if (_currentPage == HIDROL_PAGE2)   _hydroView.updateDetail();
    else if (_currentPage == PH_PAGE)        _phView.update();
    else if (_currentPage == PH_DOSER_PAGE)  _phView.updateDetail();
    else if (_currentPage == RX_PAGE)        _rxView.update();
    else if (_currentPage == PARTY_PAGE)     _partyView.update();

    // 5. Читаем UART в конце (для обработки ответов, пришедших во время отрисовки)
    processUart();
}

// =====================================================
//   Приём UART
// =====================================================

void App::processUart() {
    while (Serial1.available()) {
        char c = (char)Serial1.read();

        // Конец строки: \r, \n или байт 0xFF (стандартный разделитель Nextion)
        if (c == '\r' || c == '\n' || (uint8_t)c == 0xFF) {
            if (_rxIndex > 0) {
                _rxBuffer[_rxIndex] = '\0';

                bool handled = false;
                
                // Пытаемся передать команду контроллерам
                for (uint8_t i = 0; i < _handlerCount; i++) {
                    if (_handlers[i]->processCommand(_rxBuffer)) {
                        handled = true;
                        break;
                    }
                }

                // Если контроллеры не распознали команду, пробуем обработать как переход по странице
                if (!handled) {
                    processPageCommand(_rxBuffer);
                }

                _rxIndex = 0; // Сбрасываем буфер
            }
        } else {
            // Защита от переполнения буфера
            if (_rxIndex < sizeof(_rxBuffer) - 1) {
                _rxBuffer[_rxIndex++] = c;
            }
        }
    }
}

// =====================================================
//   Обработка команд страниц
// =====================================================

void App::processPageCommand(const char* cmd) {
    if (strcmp(cmd, "GET_MAIN_PAGE") == 0) {
        _currentPage = MAIN_PAGE;
        _homeView.update();
        return;
    }

    if (strcmp(cmd, "GET_EQUIP_PAGE") == 0) {
        _currentPage = EQUIPMENT;
        _equipmentView.update();
        return;
    }

    if (strcmp(cmd, "GET_HEAT_PAGE") == 0) {
        _currentPage = HEAT_PAGE;
        _heaterView.update();
        return;
    }

    if (strcmp(cmd, "GET_PUMP_SCHEDULE") == 0) {
        _pumpView.update();
        return;
    }

    if (strcmp(cmd, "GET_UV_PAGE") == 0) {
        _currentPage = UV_PAGE;
        _uvView.update();
        return;
    }

    if (strcmp(cmd, "GET_HIDROL_PAGE") == 0) {
        _currentPage = HIDROL_PAGE;
        _hydroView.update();
        return;
    }

    if (strcmp(cmd, "GET_HIDROL_PAGE2") == 0) {
        _currentPage = HIDROL_PAGE2;
        _hydroView.updateDetail();
        return;
    }

    if (strcmp(cmd, "GET_PH_PAGE") == 0) {
        _currentPage = PH_PAGE;
        _phView.update();
        return;
    }

    if (strcmp(cmd, "GET_ACID_PAGE") == 0) {
        _currentPage = PH_DOSER_PAGE;
        _phView.updateDetail();
        return;
    }

    if (strcmp(cmd, "GET_RX_PAGE") == 0) {
        _currentPage = RX_PAGE;
        _rxView.update();
        return;
    }

    if (strcmp(cmd, "GET_PARTY_PAGE") == 0) {
        _currentPage = PARTY_PAGE;
        _partyView.update();
        return;
    }
}