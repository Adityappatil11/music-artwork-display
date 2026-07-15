#include "ili9341.hpp"

#include "display.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace
{
    constexpr TickType_t SOFTWARE_RESET_DELAY = pdMS_TO_TICKS(5);
    constexpr TickType_t SLEEP_OUT_DELAY = pdMS_TO_TICKS(120);
}

void ili9341::initialize()
{
    display::reset();

    display::sendCommand(ili9341::SOFTWARE_RESET);
    vTaskDelay(SOFTWARE_RESET_DELAY);

    display::sendCommand(ili9341::SLEEP_OUT);
    vTaskDelay(SLEEP_OUT_DELAY);

    display::sendCommand(ili9341::DISPLAY_ON);
}
