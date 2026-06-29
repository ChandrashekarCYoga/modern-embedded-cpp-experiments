#pragma once

#include "spi_status.hpp"

#include <concepts>
#include <cstdint>
#include <span>

template<typename T>
concept Resettable =
    requires(T& device)
{
    { device.reset() } -> std::same_as<void>;
};

template<typename T>
concept ReadyCheckable =
    requires(const T& device)
{
    { device.is_ready() } -> std::same_as<bool>;
};

template<typename T>
concept SpiTransferDevice =
    requires(
        T& device,
        std::span<const std::uint8_t> tx,
        std::span<std::uint8_t> rx)
{
    {
        device.transfer(tx, rx)
    } -> std::same_as<SpiTransferStatus>;
};

template<typename T>
concept BleSpiDevice =
    Resettable<T> &&
    ReadyCheckable<T> &&
    SpiTransferDevice<T>;
