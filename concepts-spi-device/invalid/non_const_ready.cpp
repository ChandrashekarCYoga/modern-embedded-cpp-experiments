#include "initialize_ble_device.hpp"

#include <cstdint>
#include <span>

struct NonConstReadyDevice
{
    void reset() {}

    bool is_ready()
    {
        return true;
    }

    SpiTransferStatus transfer(
        std::span<const std::uint8_t>,
        std::span<std::uint8_t>)
    {
        return SpiTransferStatus::success;
    }
};

int main()
{
    NonConstReadyDevice device;
    (void)initialize_ble_device(device);
}
