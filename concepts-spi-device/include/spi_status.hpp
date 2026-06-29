#pragma once

enum class SpiTransferStatus
{
    success,
    timeout,
    bus_busy,
    io_failure
};
