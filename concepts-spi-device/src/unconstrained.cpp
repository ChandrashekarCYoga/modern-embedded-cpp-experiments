#include "mock_spi_device.hpp"
#include "spi_status.hpp"

#include <array>
#include <cstdint>
#include <cstdlib>
#include <span>

template<typename Device>
SpiTransferStatus initialize_unconstrained(Device& device)
{
    device.reset();

    if (!device.is_ready())
    {
        return SpiTransferStatus::io_failure;
    }

    constexpr std::array<std::uint8_t, 2> command{0x01, 0x00};
    std::array<std::uint8_t, 2> response{};

    return device.transfer(
        std::span<const std::uint8_t>{command},
        std::span<std::uint8_t>{response});
}

int main()
{
    MockSpiDevice device{};

    return initialize_unconstrained(device) == SpiTransferStatus::success
        ? EXIT_SUCCESS
        : EXIT_FAILURE;
}
