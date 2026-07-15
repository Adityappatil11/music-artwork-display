#include "app.hpp"

#include "esp_log.h"

#include "bsp.hpp"
#include "display.hpp"
#include "ili9341.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "Application";

Application::Application()
{

}

void Application::initialize()
{
    ESP_LOGI(TAG, "Initializing application...");
    
    bsp::initialize();
    display::initialize();
}

void Application::run()
{
    ESP_LOGI(TAG, "Running application...");

    ili9341::fillScreen(ili9341::COLOR_RED); 
    while (true)
    {
        vTaskDelay(portMAX_DELAY);
    }

}