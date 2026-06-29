#include "initialize_ble_device.hpp"
#include "mock_spi_device.hpp"

#include <cstdlib>

int main()
{
    MockSpiDevice device{};

    const auto status = initialize_ble_device(device);

    const bool passed =
        status == SpiTransferStatus::success &&
        device.reset_called() &&
        device.transfer_called();

    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
