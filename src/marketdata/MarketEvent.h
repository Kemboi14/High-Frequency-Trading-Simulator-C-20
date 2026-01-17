#pragma once

#include "common/Types.h"

namespace hft {

enum class EventType : uint8_t { Add, Cancel, Modify, Trade };

struct MarketEvent {
  EventType type;
  OrderId order_id;
  Price price;
  Quantity quantity;
  Side side;
  Timestamp timestamp;
};

} // namespace hft
