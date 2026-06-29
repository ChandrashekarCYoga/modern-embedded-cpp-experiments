#pragma once

#include "spi_concepts.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>

class MockSpiDevice
{
public:
    void reset()
    {
        reset_called_ = true;
    }

    [[nodiscard]]
    bool is_ready() const
    {
        return ready_;
    }

    SpiTransferStatus transfer(
        std::span<const std::uint8_t> tx,
        std::span<std::uint8_t> rx)
    {
        if (!ready_)
        {
            return SpiTransferStatus::io_failure;
        }

        const auto count = std::min(tx.size(), rx.size());

        for (std::size_t index = 0; index < count; ++index)
        {
            rx[index] = tx[index];
        }

        transfer_called_ = true;
        return SpiTransferStatus::success;
    }

    void set_ready(bool ready)
    {
        ready_ = ready;
    }

    [[nodiscard]]
    bool reset_called() const
    {
        return reset_called_;
    }

    [[nodiscard]]
    bool transfer_called() const
    {
        return transfer_called_;
    }

private:
    bool ready_{true};
    bool reset_called_{false};
    bool transfer_called_{false};
};

static_assert(BleSpiDevice<MockSpiDevice>);
