#include "display.hpp"

#include "ili9341.hpp"

#include "bsp.hpp"

#include "esp_log.h"

#include "driver/spi_master.h"

#include "freertos/FreeRTOS.h"

#include "freertos/task.h"

namespace
{
    static constexpr int DISPLAY_SPI_CLOCK_HZ = 40 * 1000 * 1000;
    static constexpr int DISPLAY_QUEUE_SIZE = 7;
    static constexpr int MAX_TRANSFER_SIZE = 4096;

    static constexpr int DISPLAY_RESET_ASSERT_MS = 10;
    static constexpr int DISPLAY_RESET_RELEASE_MS = 120;

    static const char *TAG = "Display";

    static spi_device_handle_t displayHandle = nullptr;

    void transmit(const void *buffer, std::size_t bytes)
    {
        spi_transaction_t transaction{};
        transaction.length = bytes * 8;
        transaction.tx_buffer = buffer;

        ESP_ERROR_CHECK(spi_device_transmit(displayHandle, &transaction));
    }

    void initializeSpiBus()
    {
        spi_bus_config_t busConfig{};
        busConfig.miso_io_num = bsp::pins::TFT_MISO;
        busConfig.mosi_io_num = bsp::pins::TFT_MOSI;
        busConfig.sclk_io_num = bsp::pins::TFT_SCLK;
        busConfig.quadwp_io_num = -1;
        busConfig.quadhd_io_num = -1;
        busConfig.max_transfer_sz = MAX_TRANSFER_SIZE;

        ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &busConfig, SPI_DMA_CH_AUTO));
        ESP_LOGI(TAG, "SPI bus initialized.");
    }

    void registerDisplay()
    {
        spi_device_interface_config_t deviceConfig{};
        deviceConfig.clock_speed_hz = DISPLAY_SPI_CLOCK_HZ;
        deviceConfig.mode = 0;
        deviceConfig.spics_io_num = bsp::pins::TFT_CS;
        deviceConfig.queue_size = DISPLAY_QUEUE_SIZE;
        deviceConfig.flags = 0;

        ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &deviceConfig, &displayHandle));
        ESP_LOGI(TAG, "Display device registered.");
    }
}

void display::initialize()
{
    ESP_LOGI(TAG, "Initializing display...");

    initializeSpiBus();
    registerDisplay();

    ili9341::initialize();
}

void display::sendCommand(uint8_t command)
{
    bsp::setDisplayDataCommand(false);
    transmit(&command, 1);
}

void display::sendData(const uint8_t *data, std::size_t length)
{
    bsp::setDisplayDataCommand(true);
    transmit(data, length);
}

void display::sendData(const uint8_t data)
{
    sendData(&data,1);
}

void display::reset()
{
    ESP_LOGI(TAG, "Resetting display...");

    bsp::setDisplayReset(false);
    vTaskDelay(pdMS_TO_TICKS(DISPLAY_RESET_ASSERT_MS));
    bsp::setDisplayReset(true);
    vTaskDelay(pdMS_TO_TICKS(DISPLAY_RESET_ASSERT_MS));
    bsp::setDisplayReset(false);
    vTaskDelay(pdMS_TO_TICKS(DISPLAY_RESET_RELEASE_MS));

    ESP_LOGI(TAG, "Display reset complete.");
}