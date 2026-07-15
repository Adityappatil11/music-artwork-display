#include "bsp.hpp"

#include "esp_log.h"

static const char *TAG = "BSP";

void bsp::initialize()
{
    ESP_LOGI(TAG, "Initializing BSP...");

    gpio_config_t io_config{};
    io_config.pin_bit_mask =    (1ull << pins::TFT_RST) | 
                                (1ull << pins::TFT_BL)  |
                                (1ULL << pins::TFT_DC);
    io_config.mode = GPIO_MODE_OUTPUT;
    io_config.pull_up_en = GPIO_PULLUP_DISABLE;
    io_config.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_config.intr_type = GPIO_INTR_DISABLE;

    ESP_ERROR_CHECK(gpio_config(&io_config));

    //turn on the backlight
    setBacklight(true);

    ESP_LOGI(TAG, "BSP initialization complete.");
}

void bsp::setBacklight(bool on)
{
    ESP_ERROR_CHECK(gpio_set_level(pins::TFT_BL,on ? 1 : 0));
}

void bsp::setDisplayDataCommand(bool isData){
    ESP_ERROR_CHECK(gpio_set_level(pins::TFT_DC,isData ? 1 : 0));
}

void bsp::setDisplayReset(bool asserted)
{
    ESP_ERROR_CHECK(gpio_set_level(pins::TFT_RST, asserted ? 0 : 1));     //active low reset
}