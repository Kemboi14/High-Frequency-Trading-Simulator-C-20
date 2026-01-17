#pragma once

#include <cstdint>
#include <iostream>

namespace hft {

    using OrderId = uint64_t;
    using Price = int64_t;     // Fixed-point: price * 10^4 (e.g., 4 decimal places)
    using Quantity = uint64_t;
    using Timestamp = uint64_t; // Nanoseconds since epoch or start

    enum class Side : uint8_t {
        Buy,
        Sell
    };

    enum class OrderType : uint8_t {
        Market,
        Limit
    };

    inline std::ostream& operator<<(std::ostream& os, Side side) {
        return os << (side == Side::Buy ? "BUY" : "SELL");
    }

} // namespace hft
