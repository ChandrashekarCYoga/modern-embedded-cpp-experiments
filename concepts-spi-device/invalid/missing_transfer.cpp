#include "initialize_ble_device.hpp"

struct MissingTransferDevice
{
    void reset() {}
    bool is_ready() const { return true; }
};

static_assert(!BleSpiDevice<MissingTransferDevice>);

#if defined(COMPILE_INVALID_EXAMPLE)
int main()
{
    MissingTransferDevice device{};
    (void)initialize_ble_device(device);
}
#endif
