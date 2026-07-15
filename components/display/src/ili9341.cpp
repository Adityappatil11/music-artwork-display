#include "ili9341.hpp"

#include "display.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

namespace
{
    constexpr TickType_t SOFTWARE_RESET_DELAY = pdMS_TO_TICKS(5);
    constexpr TickType_t SLEEP_OUT_DELAY = pdMS_TO_TICKS(120);
    constexpr TickType_t DISPLAY_ON_DELAY = pdMS_TO_TICKS(20);

    constexpr uint16_t HEIGHT = 240;
    constexpr uint16_t WIDTH  = 320;

    constexpr std::size_t MAX_TRANSFER_SIZE = 4096;
    constexpr std::size_t PIXEL_BUFFER_SIZE = 512;
    constexpr std::size_t PIXELS_PER_BUFFER = PIXEL_BUFFER_SIZE / 2;

    void setAddressWindow(uint16_t startX,uint16_t startY,uint16_t endX,uint16_t endY)
    {
        uint8_t columnData[4] = {0};
        uint8_t pageData[4] = {0};

        columnData[0]=static_cast<uint8_t>(startX>>8);
        columnData[1]=static_cast<uint8_t>(startX);

        columnData[2]=static_cast<uint8_t>(endX>>8);
        columnData[3]=static_cast<uint8_t>(endX);

        pageData[0]=static_cast<uint8_t>(startY>>8);
        pageData[1]=static_cast<uint8_t>(startY);

        pageData[2]=static_cast<uint8_t>(endY>>8);
        pageData[3]=static_cast<uint8_t>(endY);

        display::sendCommand(ili9341::COLUMN_ADDRESS_SET);
        display::sendData(columnData,sizeof(columnData));

        display::sendCommand(ili9341::PAGE_ADDRESS_SET);
        display::sendData(pageData,sizeof(pageData));

        display::sendCommand(ili9341::MEMORY_WRITE);
    }
}

void ili9341::initialize()
{
    display::reset();

    display::sendCommand(ili9341::SOFTWARE_RESET);
    vTaskDelay(SOFTWARE_RESET_DELAY);

    display::sendCommand(ili9341::SLEEP_OUT);
    vTaskDelay(SLEEP_OUT_DELAY);

    display::sendCommand(ili9341::PIXEL_FORMAT_SET);
    display::sendData(ili9341::PIXEL_FORMAT_RGB565);

    display::sendCommand(ili9341::MEMORY_ACCESS_CTRL);
    display::sendData(ili9341::MADCTL_MX | ili9341::MADCTL_BGR);    // MADCTL_MY for landscape mode
    
    display::sendCommand(ili9341::DISPLAY_ON);
}

void ili9341::drawPixel(uint16_t x,uint16_t y, uint16_t color)
{
    if(x >= WIDTH || y >= HEIGHT)
    {
        return;
    }

    setAddressWindow(x,y,x,y);

    uint8_t pixel[2] = {static_cast<uint8_t>(color>>8),static_cast<uint8_t>(color)};

    display::sendData(pixel,sizeof(pixel));
}

void ili9341::drawRectangle(uint16_t x,uint16_t y,uint16_t width,uint16_t length,uint16_t color)
{
    if(width==0 || length==0)
    {
        return;
    }
        
    if (x >= WIDTH || y >= HEIGHT)
    {
        return;
    }

    if (width > WIDTH - x)  //prevent overflow
    {
        width = WIDTH - x;
    }

    if (length > HEIGHT - y)    //prevent overflow
    {
        length = HEIGHT - y;
    }

    setAddressWindow(x, y, x + width - 1, y + length - 1);

    const uint8_t high = static_cast<uint8_t>(color>>8);
    const uint8_t low = static_cast<uint8_t>(color);

    uint8_t pixelBuffer[PIXEL_BUFFER_SIZE];

    for(std::size_t i=0;i<PIXEL_BUFFER_SIZE;i+=2)
    {
        pixelBuffer[i]  =  high;
        pixelBuffer[i+1]  =  low;
    }

    std::size_t totalPixels = static_cast<std::size_t>(width)*length;

    while(totalPixels>0)
    {
        std::size_t pixelsToSend = (totalPixels>PIXELS_PER_BUFFER)?PIXELS_PER_BUFFER:totalPixels;
        display::sendData(pixelBuffer,pixelsToSend*2);
        totalPixels-=pixelsToSend;
    }
}

void ili9341::fillScreen(uint16_t color)
{
    ili9341::drawRectangle(0,0,WIDTH,HEIGHT,color);
}