#pragma once

#include "common/Types.h"

namespace hft {

struct Trade {
  OrderId maker_id;
  OrderId taker_id;
  Price price;
  Quantity quantity;
  Side taker_side;
  Timestamp timestamp;
};

} // namespace hft
