#include "initialize_ble_device.hpp"
#include "mock_spi_device.hpp"

#include <cstdlib>

int main()
{
    MockSpiDevice device{};

    return initialize_ble_device(device) == SpiTransferStatus::success
        ? EXIT_SUCCESS
        : EXIT_FAILURE;
}
