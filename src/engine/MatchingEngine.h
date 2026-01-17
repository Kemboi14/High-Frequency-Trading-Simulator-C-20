#pragma once

#include "engine/OrderBook.h"
#include <vector>

namespace hft {

class MatchingEngine {
public:
  MatchingEngine();

  // Single entry point for all order updates
  std::vector<Trade> process_order(const Order &order);
  void cancel_order(OrderId order_id);
  void modify_order(OrderId order_id, Quantity new_quantity);

  const OrderBook &get_order_book() const { return order_book_; }

private:
  OrderBook order_book_;
};

} // namespace hft
