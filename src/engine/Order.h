#pragma once

#include "common/Types.h"

namespace hft {

struct Order {
  OrderId id;
  Price price;
  Quantity quantity;
  Quantity remaining_quantity;
  Side side;
  OrderType type;
  Timestamp timestamp;

  bool is_filled() const { return remaining_quantity == 0; }
};

} // namespace hft
