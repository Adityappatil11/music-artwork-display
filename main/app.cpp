#include "app.hpp"

#include "esp_log.h"

static const char *TAG = "Application";

Application::Application()
{
    //constructor
}

void Application::initialize()
{
    ESP_LOGI(TAG, "Initializing application...");

}

void Application::run()
{
    ESP_LOGI(TAG, "Running application...");

}