#pragma once

#include <cstdint>

namespace ili9341
{
    void initialize();
    
    constexpr uint8_t SOFTWARE_RESET      = 0x01;
    constexpr uint8_t SLEEP_OUT           = 0x11;
    constexpr uint8_t DISPLAY_OFF         = 0x28;
    constexpr uint8_t DISPLAY_ON          = 0x29;

    constexpr uint8_t COLUMN_ADDRESS_SET  = 0x2A;
    constexpr uint8_t PAGE_ADDRESS_SET    = 0x2B;
    constexpr uint8_t MEMORY_WRITE        = 0x2C;

    constexpr uint8_t MEMORY_ACCESS_CTRL  = 0x36;
    constexpr uint8_t PIXEL_FORMAT_SET    = 0x3A;

    constexpr uint8_t PIXEL_FORMAT_RGB565 = 0x55;
    constexpr uint8_t PIXEL_FORMAT_RGB666 = 0x66;

    constexpr uint8_t MADCTL_MY = 0x80; // Row Address Order
    constexpr uint8_t MADCTL_MX = 0x40; // Column Address Order
    constexpr uint8_t MADCTL_MV = 0x20; // Row/Column Exchange
    constexpr uint8_t MADCTL_ML = 0x10; // Vertical Refresh
    constexpr uint8_t MADCTL_BGR = 0x08; // RGB-BGR Order
}