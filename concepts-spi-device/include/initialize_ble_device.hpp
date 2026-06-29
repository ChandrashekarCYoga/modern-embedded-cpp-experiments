#pragma once

#include "spi_concepts.hpp"

#include <array>
#include <cstdint>
#include <span>

template<BleSpiDevice Device>
SpiTransferStatus initialize_ble_device(Device& device)
{
    device.reset();

    if (!device.is_ready())
    {
        return SpiTransferStatus::io_failure;
    }

    // Illustrative bytes only; not a real product protocol.
    constexpr std::array<std::uint8_t, 2> command{0x01, 0x00};
    std::array<std::uint8_t, 2> response{};

    return device.transfer(
        std::span<const std::uint8_t>{command},
        std::span<std::uint8_t>{response});
}
