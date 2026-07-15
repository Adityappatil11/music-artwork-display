#pragma once

#include <cstddef>
#include <cstdint>

namespace display
{
    void initialize();

    void reset();

    void sendCommand(uint8_t command);

    void sendData(const uint8_t *data, std::size_t length);
    void sendData(const uint8_t data);
}