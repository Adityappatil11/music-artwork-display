#pragma once

#include "driver/gpio.h"

namespace bsp
{
    void initialize();

    void setBacklight(bool on);

    void setDisplayReset(bool active);

    void setDisplayDataCommand(bool isdata);
    
    namespace pins
    {
    constexpr gpio_num_t TFT_CS = GPIO_NUM_5;
    constexpr gpio_num_t TFT_MOSI = GPIO_NUM_18;
    constexpr gpio_num_t TFT_MISO = GPIO_NUM_19;
    constexpr gpio_num_t TFT_SCLK = GPIO_NUM_14;
    constexpr gpio_num_t TFT_DC = GPIO_NUM_27;
    constexpr gpio_num_t TFT_RST = GPIO_NUM_33;
    constexpr gpio_num_t TFT_BL = GPIO_NUM_32;
    }
}