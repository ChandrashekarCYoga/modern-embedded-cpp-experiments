#include "initialize_ble_device.hpp"

#include <cstdint>
#include <span>

struct WrongReturnTypeDevice
{
    void reset() {}
    bool is_ready() const { return true; }

    bool transfer(
        std::span<const std::uint8_t>,
        std::span<std::uint8_t>)
    {
        return true;
    }
};

static_assert(!BleSpiDevice<WrongReturnTypeDevice>);

#if defined(COMPILE_INVALID_EXAMPLE)
int main()
{
    WrongReturnTypeDevice device{};
    (void)initialize_ble_device(device);
}
#endif
